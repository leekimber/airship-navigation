# Wind Drift Compensation (I-Term)

## Overview

The autopilot now includes **integral wind drift compensation** — a feature that automatically compensates for persistent crosswinds by "crabbing" into the wind.

**Status:** Implemented, requires flight testing and tuning.

---

## How It Works

### The Problem: Reactive-Only Steering

Without I-term, the autopilot is purely reactive:
```
Wind pushes airship right → GPS shows course deviation → Steer left to correct
Wind continues pushing → Airship drifts right again → Steer left again
Result: Constant oscillation, never learns from the wind
```

### The Solution: Integral Term

The I-term accumulates heading errors over time and applies a constant offset:
```
Wind pushes airship right → Heading error recorded in errors.headingsArray[]
Errors accumulate over 10 samples → I-term calculates average bias
I-term adds constant left steering offset → Airship crabs into the wind
Result: Straight ground track, no oscillation
```

---

## Implementation Details

### Data Source

The existing `errors.headingsArray[10]` stores the last 10 heading errors:
```cpp
// Populated in course_report(), line 163-171
for(int i = 0; i < error_max; i++){
    errors.headingsArray[i] = errors.headingsArray[i + 1];  // Shift older values
}
if (heading != remaining_heading){
    errors.headingsArray[error_max - 1] = (remaining_heading - heading);
} else {
    errors.headingsArray[error_max - 1] = 0;
}
```

### I-Term Calculation

```cpp
// course_calcs.ino, line 173-180
int integral_error = 0;
for(int i = 0; i < error_max; i++) {
    integral_error += errors.headingsArray[i];
}
integral_error = integral_error / error_max;  // Average error
int i_correction = integral_error * KI_GAIN;
```

### Final Steering Output

```cpp
int steer_adj = course_correction(remaining_heading, heading);  // P-term
steer_adj += i_correction;  // Add I-term
adjust_rudder(steer_adj);
```

### Configuration

**File:** `includes.h`

```cpp
#define KI_GAIN 2  // I-term gain (tunable)
```

---

## Testing Procedure

### Benchtop Test (No Flight Required)

1. **Upload the code** to your Teensy-based test rig
2. **Open Serial Monitor** at 9600 baud
3. **Set a distant destination** (e.g., the Portugal coordinates: 40.418724, -7.964408)
4. **Observe the output:**
   ```
   steer_adj: 15
   I-term correction: 0
   ```
5. **Simulate wind drift** by rotating the board between GPS readings
6. **Watch the I-term build:**
   ```
   steer_adj: 12
   I-term correction: 2
   ```
   ```
   steer_adj: 10
   I-term correction: 4
   ```
   ```
   steer_adj: 8
   I-term correction: 6  // I-term increasing as error accumulates
   ```

### Expected Behavior

| Scenario | I-Term Behavior |
|----------|-----------------|
| No wind (perfect course) | Stays at 0 |
| Constant crosswind | Builds to a steady value (e.g., 5-15°) |
| Changing wind | Adapts slowly (over 10 GPS updates) |
| GPS signal noise | Averages out (no runaway) |

---

## Tuning KI_GAIN

### Start Conservative

```cpp
#define KI_GAIN 1  // Very conservative, slow to adapt
```

**Expected:** I-term responds slowly. Safe for first flight tests.

### Increase Gradually

```cpp
#define KI_GAIN 2  // Default (current setting)
#define KI_GAIN 3  // Moderate response
#define KI_GAIN 5  // Aggressive (may oscillate)
```

### Signs of Too-High Gain

- Rudder constantly moving (hunting)
- Course oscillates left/right
- I-term overshoots and reverses

### Signs of Too-Low Gain

- Airship drifts in crosswind without correction
- I-term takes many samples to build
- Ground track shows S-curves

---

## Serial Output

The autopilot now outputs I-term data for debugging:

```
Destination: Site
Altitude: 125.3m, 411.1feet
Current Journey Information:
Last Distance Km: 0.0234
Last Heading: 245 degrees
Last speed: 12.5 km/h
Error Data:
biggest distance error: 0.000023
errors.headingsArray[]: 0, 0, 2, 3, 1, 0, 2, 1, 0, 0,
steer_adj: -5
I-term correction: 2
Remaining Journey Information:
Remaining Distance Km: 4523.420
```

**Key fields:**
- `errors.headingsArray[]` — Raw error samples (sum indicates wind bias)
- `steer_adj:` — P-term correction (reactive)
- `I-term correction:` — I-term offset (predictive)

---

## Limitations

### What I-Term Can Do

- Compensate for **steady crosswinds**
- Reduce course oscillation
- Improve ground track accuracy

### What I-Term Cannot Do

- Predict **gusting** or changing winds
- Replace true wind sensing (no airspeed measurement)
- Compensate faster than the GPS update rate (10 seconds per sample)

### Wind-Up Protection

The current implementation has no wind-up protection. If the airship cannot steer (e.g., motor off, rudder disconnected), the I-term will accumulate indefinitely.

**Future improvement:** Add I-term clamping:
```cpp
// Clamp I-term to prevent wind-up
if (i_correction > 45) i_correction = 45;
if (i_correction < -45) i_correction = -45;
```

---

## Next Steps

1. **Benchtop validation** — Verify I-term builds correctly with simulated drift
2. **Tethered ground test** — Observe I-term with real GPS while stationary
3. **Free flight test** — Tune `KI_GAIN` based on actual wind performance
4. **Log analysis** — Review I-term values post-flight to understand wind conditions

---

## Related Documentation

- [PROJECT_STATUS.md](PROJECT_STATUS.md) — Navigation approach overview
- [LOW_HANGING_FRUIT.md](LOW_HANGING_FRUIT.md) — Other software-only features
- [BENCHTOP_TEST_RIG.md](BENCHTOP_TEST_RIG.md) — Test setup instructions
