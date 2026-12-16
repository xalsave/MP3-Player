// Prueba Plan B: ESP32 clásico → A2DP → auriculares BT.
// MP3 en flash → decodificador Helix → búfer PCM → pila Bluetooth (SBC) → auriculares.
//
// Controles:
//   · Botones de los auriculares (AVRCP): play/pausa, siguiente/anterior (= ±10 s), volumen
//   · Monitor serie (115200), letra + Enter: p play/pausa | + / - volumen | f / b ±10 s | r reinicio | ? estado

#include <Arduino.h>
#include "BluetoothA2DPSource.h"
#include "MP3DecoderHelix.h"
#include "freertos/stream_buffer.h"

// ---------- 1. El MP3, metido en el binario por board_build.embed_files ----------
extern const uint8_t mp3_start[] asm("_binary_clip_clip_mp3_start");
extern const uint8_t mp3_end[]   asm("_binary_clip_clip_mp3_end");
static size_t mp3_pos = 0;                   // byte por el que va el decodificador
static volatile size_t bytes_por_seg = 24000;  // se corrige con la cabecera MP3

// ---------- 2. Búfer PCM entre el decodificador (loop) y el Bluetooth (su tarea) ----------
static StreamBufferHandle_t pcm;
static const size_t PCM_BYTES = 24 * 1024;  // ~140 ms a 44,1 kHz estéreo 16 bit

// ---------- 3. Estado ----------
static volatile bool pausado = false;
static volatile int salto_pendiente = 0;  // segundos; lo pide la tarea BT, lo hace loop()

BluetoothA2DPSource a2dp;
A2DPNoVolumeControl sin_volumen_digital;  // el PCM sale íntegro: el volumen lo ponen los auriculares

void alSalirPCM(MP3FrameInfo &info, short *muestras, size_t n, void *) {
  bytes_por_seg = info.bitrate / 8;
  xStreamBufferSend(pcm, muestras, n * sizeof(short), portMAX_DELAY);
}
libhelix::MP3DecoderHelix mp3(alSalirPCM);

// La pila BT pide 'n' tramas (L+R). Nunca debe bloquear: si falta audio, silencio.
int32_t alPedirAudio(Frame *f, int32_t n) {
  size_t bytes = pausado ? 0 : xStreamBufferReceive(pcm, f, n * sizeof(Frame), 0);
  for (int i = bytes / sizeof(Frame); i < n; i++) f[i] = Frame(0);
  return n;
}

bool alEncontrar(const char *nombre, esp_bd_addr_t, int rssi) {
  Serial.printf("  visto: \"%s\" (RSSI %d dBm)\n", nombre, rssi);
  return strstr(nombre, "770") || strcasestr(nombre, "JBL");
}

void alCambiarConexion(esp_a2d_connection_state_t s, void *) {
  Serial.printf("[BT] %s\n", a2dp.to_str(s));
}

// ---------- 4. Botones de los auriculares (AVRCP passthrough) ----------
// Los auriculares son el "mando" (CT) y el ESP32 el "aparato" (TG).
// Llega cada tecla dos veces: al pulsar y al soltar. Actuamos al soltar.
void alBotonAuriculares(uint8_t tecla, bool soltado) {
  Serial.printf("[AVRCP] tecla 0x%02X %s\n", tecla, soltado ? "soltada" : "pulsada");
  if (!soltado) return;
  switch (tecla) {
    case ESP_AVRC_PT_CMD_PLAY:  pausado = !pausado; break;  // algunos solo mandan PLAY
    case ESP_AVRC_PT_CMD_PAUSE:
    case ESP_AVRC_PT_CMD_STOP:  pausado = true; break;
    case ESP_AVRC_PT_CMD_FORWARD:  salto_pendiente = +10; break;
    case ESP_AVRC_PT_CMD_BACKWARD: salto_pendiente = -10; break;
  }
}

void saltar(long segundos) {
  int64_t p = (int64_t)mp3_pos + (int64_t)segundos * bytes_por_seg;  // 64 bit: con -100000 s, 32 bit desborda
  size_t total = mp3_end - mp3_start;
  mp3_pos = (p < 0) ? 0 : (p >= (int64_t)total ? total - 1 : (size_t)p);
  xStreamBufferReset(pcm);
  mp3.end();
  mp3.begin();
}

void estado() {
  Serial.printf("[%s] %u / %u s  vol %d/127  %u kbps  BT %s\n", pausado ? "PAUSA" : "PLAY",
                mp3_pos / bytes_por_seg, (mp3_end - mp3_start) / bytes_por_seg,
                a2dp.get_volume(), bytes_por_seg * 8 / 1000,
                a2dp.is_connected() ? "conectado" : "buscando...");
}

static int vol = 64;  // copia propia: get_volume() da 0 hasta que alguien fija un volumen
void volumen(int paso) {
  // AVRCP "absolute volume": 0..127, lo aplican los auriculares
  if (a2dp.get_volume() > 0) vol = a2dp.get_volume();  // por si se cambió desde los auriculares
  vol = constrain(vol + paso, 0, 127);
  a2dp.set_volume(vol);
}

// Comandos por serie: una letra + Enter. Un byte suelto (ruido del arranque) no cuenta.
char leerComando() {
  static char letra = 0;
  static int largo = 0;
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      char ok = (largo == 1) ? letra : 0;
      largo = 0;
      if (ok) return ok;
    } else {
      letra = c;
      largo++;
    }
  }
  return 0;
}

void setup() {
  Serial.begin(115200);
  delay(300);
  while (Serial.available()) Serial.read();  // tira el ruido del arranque
  Serial.println("\n== Prueba A2DP: MP3 en flash -> auriculares ==");
  Serial.println("Letra + Enter: p play/pausa | +/- volumen | f/b +-10 s | r reinicio | ? estado");

  pcm = xStreamBufferCreate(PCM_BYTES, 1);
  mp3.begin();

  a2dp.set_volume_control(&sin_volumen_digital);
  a2dp.set_avrc_passthru_command_callback(alBotonAuriculares);  // activa el papel TG
  a2dp.set_ssid_callback(alEncontrar);
  a2dp.set_on_connection_state_changed(alCambiarConexion);
  a2dp.set_data_callback_in_frames(alPedirAudio);
  a2dp.set_local_name("MP3-Player");
  a2dp.set_auto_reconnect(true);  // primero llama a la última dirección (guardada en NVS); si falla, escanea
  a2dp.start();
}

void loop() {
  bool mostrar = false;
  if (char c = leerComando()) {
    mostrar = true;
    switch (c) {
      case 'p': pausado = !pausado; break;
      case '+': volumen(+8); break;
      case '-': volumen(-8); break;
      case 'f': salto_pendiente = +10; break;
      case 'b': salto_pendiente = -10; break;
      case 'r': salto_pendiente = -100000; break;
      case '?': break;
      default: mostrar = false;
    }
  }
  static bool pausado_antes = false;
  if (pausado != pausado_antes) { pausado_antes = pausado; mostrar = true; }
  if (salto_pendiente) { saltar(salto_pendiente); salto_pendiente = 0; mostrar = true; }
  if (mostrar) estado();

  if (!a2dp.is_connected() || pausado) { delay(20); return; }
  size_t total = mp3_end - mp3_start;
  if (mp3_pos >= total) { Serial.println("Fin del clip, repito."); saltar(-100000); return; }
  size_t trozo = min((size_t)512, total - mp3_pos);
  mp3.write(mp3_start + mp3_pos, trozo);  // puede bloquear si el búfer PCM está lleno
  mp3_pos += trozo;
}
