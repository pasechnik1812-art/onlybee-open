# Прошивки весов onlybee.ai

Прошивки ESP32 для тензовесов улья. Данные уходят в `POST /api/sensor/readings`
(авторизация — PAT-токен, привязанный к улью в портале).

## Варианты доставки данных

| Вариант | Узел | Аплинк | Статус |
|---|---|---|---|
| **A. Напрямую Wi-Fi** | ESP32 + HX711, шлёт сам | Wi-Fi пасеки / роутер | ✅ работает, пилот 2026-07 — [`scale-wifi/`](scale-wifi/) |
| **B1. Шлюз, аплинк Wi-Fi** | узел → ESP-NOW/BLE → шлюз | Wi-Fi | ⬜ план |
| **B2. Шлюз, аплинк GSM** | узел → ESP-NOW/BLE → шлюз | GSM-модем | ⬜ план |

B1 и B2 отличаются одним модулем в шлюзе — узлы, протокол и бэкенд общие.
План по спеке [`docs/specs/scale-provisioning.md`](../../docs/specs/scale-provisioning.md):
в прошивке узла один бинарь, два режима — есть в конфиге SSID → работает напрямую (A),
нет → ищет шлюз.

## scale-wifi — вариант A (текущий боевой)

Deep sleep между отправками: проснулся → замерил → отправил → уснул.
Вся работа в `setup()`, `loop()` пуст. Ноль (OFFSET) зашит в конфиге,
`tare()` не вызывается — иначе вес улья обнулился бы при каждом пробуждении.

### Железо

- DOIT ESP32 DEVKIT V1
- HX711: `DT → GPIO19`, `SCK → GPIO18`, `VCC → 3V3`, `GND → GND`
- Схемы и распиновка: [`hardware/schematics/`](../schematics/), состав — [`hardware/bom.md`](../bom.md)
- ⚠️ При прошивке по USB разомкнуть ключ S1 (питание 3V3 от внешнего стабилизатора) —
  см. [`schematics/README.md`](../schematics/README.md)

### Сборка и прошивка

1. Arduino IDE 2.x → Boards Manager → **esp32 by Espressif Systems**; плата «DOIT ESP32 DEVKIT V1».
2. Library Manager → **HX711** (bogde/HX711).
3. `cp scale-wifi/config.example.h scale-wifi/config.h`, заполнить Wi-Fi (2.4 ГГц!),
   PAT из портала, калибровку. `config.h` в `.gitignore` — секреты в git не попадают.
4. Прошить, Serial Monitor 115200 бод — виден замер, отправка и уход в сон.

### Телеметрия

Кроме веса шлёт здоровье устройства: `rawAdc`, `spreadRaw` (разброс замеров — контакт/ветер),
`rssiDbm`, `freeHeap`, `uptimeSec`, `bootCount`, `sendFails`, `resetReason`
(`BROWNOUT` — просадка питания). `batteryV` пока не шлёт — нет делителя (roadmap M1).

### Известные ограничения (план M1, см. roadmap)

- `client.setInsecure()` — TLS без проверки сертификата
- секреты и калибровка компилируются в бинарь → NVS-конфиг, универсальная прошивка
- нет OTA
- стоковый DevKit V1 ~10 мА в «сне» → 9–10 дней от батареи; цель ≤20 мкА на голом WROOM
