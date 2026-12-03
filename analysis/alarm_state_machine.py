"""Sensor-fusion state machine mirroring firmware/EWS_Kebakaran_Hutan.ino thresholds."""

FIRE_THRESHOLD = 2000     # Analog ADC < 2000 indicates IR flame detected
GAS_THRESHOLD = 1800      # Analog ADC > 1800 indicates elevated MQ-135 smoke/CO
TEMP_THRESHOLD = 30.0     # Degrees Celsius >= 30.0 indicates high ambient heat


def evaluate_fire_stage(flame_adc: int, gas_adc: int, temp_c: float) -> tuple[int, str, dict[str, bool]]:
    """Evaluate 3-channel corroboration stage (0=Normal .. 3=Fire Confirmed)."""
    flame_active = flame_adc < FIRE_THRESHOLD
    gas_active = gas_adc > GAS_THRESHOLD
    temp_active = temp_c >= TEMP_THRESHOLD
    flags = {
        "flame_ir": flame_active,
        "gas_mq135": gas_active,
        "temp_dht11": temp_active,
    }
    count = sum(1 for v in flags.values() if v)
    labels = {
        0: "NORMAL_GREEN",
        1: "ADVISORY_YELLOW_SHORT_BEEP",
        2: "PRE_ALARM_RED_LONG_BEEP",
        3: "CONFIRMED_FIRE_FULL_ALARM",
    }
    return count, labels[count], flags
