# Hardware TODOs

Features that require **new hardware purchases** or hardware modifications to implement.

---

## IR Remote Rudder Control

**Status:** Partially implemented — motor throttle works, rudder steering needs button mapping.

**Hardware required:** None — uses existing IR receiver.

**What to build:**

Add rudder left/right button mappings to `get_IR.ino`:

```cpp
// Add to get_IR.ino
case 0xFF10EF:  // "4" button
    Serial.println("Rudder Left");
    set_ruddera(-30);  // Turn left
    break;
case 0xFF38C7:  // "5" button  
    Serial.println("Rudder Right");
    set_ruddera(30);  // Turn right
    break;
case 0xFF5AA5:  // "6" button
    Serial.println("Mode: Manual");
    flight_mode = MANUAL;
    break;
```

**Benefit:** Full manual control for benchtop testing and emergency override.

**Effort:** Low — just mapping buttons to existing servo functions.

---

## Alternative Control Methods

If IR remote proves too limited, consider these hardware upgrades:

| Method | Hardware Required | Pros | Cons |
|--------|-------------------|------|------|
| RC transmitter (2.4GHz) | FlySky/receiver (~£40) | Proportional control, long range | New hardware, PPM/SBUS integration |
| Bluetooth/BLE | HC-05 or ESP32 (~£10) | Smartphone control | Short range, pairing complexity |
| WiFi | ESP8266/ESP32 (~£8) | Web interface, telemetry | Power hungry, latency |
| XBee/LoRa | XBee or LoRa pair (~£25) | Long range, low power | Ground station required |

---

## Future Hardware Upgrades

| Feature | Hardware Required | Priority |
|---------|-------------------|----------|
| Dual-GPS orientation | Second GPS module (~£15) | Medium |
| Airspeed sensing | Pitot tube + ADC (~£20) | Low |
| Precise altitude (AGL) | Ultrasonic/LiDAR (~£15) | Low |
| Motor feedback | Encoders or current sensor (~£10) | Low |
| Camera/FPV | Camera + VTX (~£50) | Future |

---

## Summary

**Immediate hardware task:**
- Map IR remote buttons to rudder left/right (no new parts needed)

**If IR proves limiting:**
- RC transmitter is the natural upgrade path for proportional manual control
