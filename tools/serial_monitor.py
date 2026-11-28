#!/usr/bin/env python3
"""Display and optionally save JSON observations from ESP32 BLE Guardian."""

from __future__ import annotations

import argparse
import json
import sys
from datetime import datetime, timezone
from pathlib import Path

import serial


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Read BLE Guardian JSON records from an ESP32 serial port."
    )
    parser.add_argument("--port", required=True, help="Serial port, e.g. COM5 or /dev/ttyUSB0")
    parser.add_argument("--baud", type=int, default=115200, help="Serial baud rate (default: 115200)")
    parser.add_argument("--output", type=Path, help="Optional JSONL output file")
    return parser.parse_args()


def main() -> int:
    args = parse_args()
    output_handle = None

    try:
        if args.output:
            args.output.parent.mkdir(parents=True, exist_ok=True)
            output_handle = args.output.open("a", encoding="utf-8")

        print(f"Connecting to {args.port} at {args.baud} baud. Press Ctrl+C to stop.")

        with serial.Serial(args.port, args.baud, timeout=1) as connection:
            while True:
                raw_line = connection.readline()
                if not raw_line:
                    continue

                line = raw_line.decode("utf-8", errors="replace").strip()
                if not line:
                    continue

                try:
                    record = json.loads(line)
                except json.JSONDecodeError:
                    print(f"[serial] {line}")
                    continue

                received_at = datetime.now(timezone.utc).isoformat(timespec="seconds")
                envelope = {"received_at_utc": received_at, "device_record": record}
                print(json.dumps(envelope, ensure_ascii=False))

                if output_handle:
                    output_handle.write(json.dumps(envelope, ensure_ascii=False) + "\n")
                    output_handle.flush()

    except KeyboardInterrupt:
        print("\nStopped.")
        return 0
    except serial.SerialException as exc:
        print(f"Serial error: {exc}", file=sys.stderr)
        return 2
    finally:
        if output_handle:
            output_handle.close()

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
