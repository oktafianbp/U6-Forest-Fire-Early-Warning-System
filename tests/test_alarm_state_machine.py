import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "analysis"))

from alarm_state_machine import evaluate_fire_stage  # noqa: E402


class ForestFireFusionTests(unittest.TestCase):
    def test_baseline_and_escalation_levels(self):
        self.assertEqual(evaluate_fire_stage(3200, 900, 26.5)[:2], (0, "NORMAL_GREEN"))
        self.assertEqual(evaluate_fire_stage(3200, 1950, 27.0)[:2], (1, "ADVISORY_YELLOW_SHORT_BEEP"))
        self.assertEqual(evaluate_fire_stage(1200, 2100, 28.0)[:2], (2, "PRE_ALARM_RED_LONG_BEEP"))
        self.assertEqual(evaluate_fire_stage(1200, 2100, 30.0)[:2], (3, "CONFIRMED_FIRE_FULL_ALARM"))


if __name__ == "__main__":
    unittest.main()
