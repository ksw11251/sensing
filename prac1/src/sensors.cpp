#include "sensors.h"
#include <Arduino.h>

static const uint8_t LIGHT_PIN = A0;

// 샘플링 주기
static const uint32_t SAMPLE_DT_MS = 50;

// IIR 저역통과 필터 계수 (0.05~0.2 사이에서 튜닝)
static const float ALPHA = 0.1f;

static uint32_t last_sample_ms = 0;
static float light_filtered = 0.0f;

// 캘리브레이션 (나중에 실험으로 맞추기)
static int adc_min = 50;   // 어두울 때
static int adc_max = 950;  // 밝을 때

static float clamp01(float x){
  if (x < 0.0f) return 0.0f;
  if (x > 1.0f) return 1.0f;
  return x;
}

void sensors_init(){
  pinMode(LIGHT_PIN, INPUT);
  last_sample_ms = 0;
  light_filtered = 0.0f;
}

void sensors_update(uint32_t now_ms){
  if (now_ms - last_sample_ms < SAMPLE_DT_MS) return;
  last_sample_ms = now_ms;

  int raw = analogRead(LIGHT_PIN); // 0~1023

  // 정규화(0~1)
  float norm = (raw - adc_min) / float(adc_max - adc_min);
  norm = clamp01(norm);

  // 저역통과(IIR)
  light_filtered = (1.0f - ALPHA) * light_filtered + ALPHA * norm;
}

float sensors_get_light(){
  return light_filtered;
}