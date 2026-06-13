# Voltage Level Shifter Documentation

## ⚠️ Problem

**Arduino Nano** works at **5V logic level**  
**ESP8266-01** works at **3.3V logic level**

Connecting directly will **damage the ESP8266-01**!

---

## ✅ Solution: Voltage Divider

### Circuit Diagram

```
Arduino Nano TX (5V) ──[R1: 1kΩ]──┬── ESP8266-01 RX (3.3V Max)
                                   │
                              [R2: 2kΩ]
                                   │
                                  GND

Vout = Vin × (R2 / (R1 + R2))
Vout = 5V × (2kΩ / 3kΩ) = 3.33V ✓
```

### ESP8266-01 TX → Arduino Nano RX

**No level shifter needed!**  
- ESP8266 TX outputs 3.3V
- Arduino Nano recognizes anything above 2.0V as HIGH
- **Direct connection is safe** ✓

---

## 📋 Required Components

| Component | Quantity | Notes |
|-----------|----------|-------|
| 1kΩ Resistor | 1 | Brown-Black-Red (or 4-band code) |
| 2kΩ Resistor | 1 | Red-Black-Red (or 4-band code) |
| Breadboard | 1 | For prototyping |
| Jumper Wires | 3+ | Male-to-male |

---

## 🔌 Pin Connections

### Arduino Nano → ESP8266-01

| Arduino Nano | Connection | ESP8266-01 |
|--------------|------------|------------|
| TX (D1) | → 1kΩ → 2kΩ divider → | RX |
| RX (D0) | ← Direct connection ← | TX |
| GND | ──────────────────── | GND |
| 5V | ──────────────────── | VCC (via 3.3V regulator) |

### ESP8266-01 Power Supply

> [!CAUTION]
> ESP8266-01 requires **3.3V** power supply!

**Option 1: External 3.3V Regulator** (Recommended)
```
Arduino 5V ──→ [LD1117V33] ──→ ESP8266 VCC (3.3V)
                    │
                   GND
```

**Option 2: Use dedicated 3.3V output** (if available on board)

---

## 🧪 Testing Procedure

### Step 1: Build Voltage Divider

1. Insert 1kΩ resistor on breadboard
2. Insert 2kΩ resistor connecting to GND
3. Junction point = ESP8266 RX

### Step 2: Verify Voltage

**Equipment needed**: Multimeter

1. Connect Arduino TX to voltage divider input
2. Upload simple sketch to Arduino:
   ```cpp
   void setup() {
       pinMode(1, OUTPUT);  // TX pin
       digitalWrite(1, HIGH);
   }
   void loop() {}
   ```
3. Measure voltage at junction point
4. **Expected: 3.0V - 3.6V** (3.3V nominal)
5. If voltage > 3.6V: **STOP! Check resistor values**

### Step 3: Connect ESP8266

1. Power ESP8266 with **3.3V only**
2. Connect voltage divider output to ESP8266 RX
3. Connect ESP8266 TX directly to Arduino RX
4. Connect GND together

### Step 4: Test Communication

Upload test code:

**Arduino:**
```cpp
void setup() {
    Serial.begin(9600);
}
void loop() {
    Serial.println("Hello ESP");
    delay(1000);
}
```

**ESP8266:**
```cpp
void setup() {
    Serial.begin(9600);
}
void loop() {
    if (Serial.available()) {
        String data = Serial.readStringUntil('\n');
        Serial.println("Received: " + data);
    }
}
```

**Success criteria**: ESP8266 echoes back messages

---

## ⚡ Alternative: Logic Level Converter Module

If you have a bidirectional level shifter module (e.g., TXS0108E):

```
Arduino Nano 5V     Level Shifter     ESP8266-01 3.3V
     TX     ←──→   [TXS0108E]   ←──→      RX
     RX     ←──→   [TXS0108E]   ←──→      TX
    GND     ───────────┬─────────────     GND
     5V ───────→ HV   │   LV ←─────── 3.3V power
                      GND
```

**Advantages:**
- ✅ Automatic bidirectional conversion
- ✅ No calculation needed
- ✅ Supports multiple signals

**Disadvantages:**
- ❌ Extra cost (~$1-2)
- ❌ Requires more breadboard space

---

## 📊 Comparison Table

| Method | Cost | Complexity | Safety |
|--------|------|------------|--------|
| **Voltage Divider** | < $0.10 | Low | ✅ Safe if tested |
| **Level Shifter Module** | ~$1-2 | Very Low | ✅ Very Safe |

---

## 🚨 Safety Checklist

Before powering on:

- [ ] Verified resistor values with multimeter
- [ ] Calculated voltage = 3.0V - 3.6V
- [ ] ESP8266 VCC connected to 3.3V (NOT 5V!)
- [ ] All GND connections made
- [ ] No direct 5V connection to ESP8266 pins
- [ ] Voltage divider tested with multimeter

**If any item fails, DO NOT power on!**

---

## 🔧 Troubleshooting

| Problem | Possible Cause | Solution |
|---------|----------------|----------|
| ESP8266 not responding | Wrong voltage | Check divider output voltage |
| Garbage characters on serial | Baud rate mismatch | Ensure both use same baud |
| ESP8266 resets randomly | Insufficient power | Use dedicated 3.3V supply with capacitor |
| No communication at all | Wrong RX/TX connection | Swap RX/TX connections |

---

## 📚 Reference

- ESP8266 Datasheet: VIH (min) = 2.0V, VIL (max) = 0.8V
- Arduino Nano: VOH = 4.5V - 5V
- Voltage divider formula: Vout = Vin × R2/(R1+R2)
