#!/usr/bin/env python3
"""Run the DP10 display compatibility test from RAM."""
import argparse
import hashlib
from pathlib import Path
import sys
import time
import serial

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'stub'))
import stubtool as rom
LOAD = 0x10000
EXPECTED = '9f479c56ecfa1692d2fe9a9e4f6020db9265bf67f9ae36947cb97ab9c4fc8525'

def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--port', default='/dev/ttyUSB2')
    args = ap.parse_args()
    image = (ROOT / 'experiments/ram-engine-data/build/diag.bin').read_bytes()
    if len(image) != 5648 or hashlib.sha256(image).hexdigest() != EXPECTED:
        raise RuntimeError('diagnostic image does not match the checked build')
    image += b'\xff' * (-len(image) % rom.BLOCK)
    if len(image) > 0x2000:
        raise RuntimeError('image exceeds RAM window')
    with rom.open_port(serial, args.port) as port:
        radio = rom.Radio(port)
        print('Radio OFF; turn it on now. Sending only ROM RAM-load and start commands.', flush=True)
        answered = radio.wait_for_radio(120)
        if not answered:
            port.write(rom.ROM_REPLY)
        time.sleep(0.2 if answered else 0.05)
        reply = radio.read_exact(256, 0.02)
        if rom.ROM_GAVE_UP in reply:
            raise radio.rom_late(reply)
        if rom.ROM_REPLY in reply:
            radio.echo = True
        for i in range(len(image) // rom.BLOCK):
            address = LOAD + i * rom.BLOCK
            payload = address.to_bytes(4, 'big') + b'\x00\x00\x00\x40' + image[i*rom.BLOCK:(i+1)*rom.BLOCK]
            frame = rom.rom_cmd(0x18, payload)
            for attempt in range(3):
                port.reset_input_buffer()
                port.write(frame)
                ok, got = radio.rom_ack(frame, 1.0)
                if ok:
                    break
                if rom.ROM_GAVE_UP in got:
                    raise radio.rom_late(got)
            else:
                raise radio.rom_error('RAM block not acknowledged', got)
        port.reset_input_buffer()
        frame = rom.rom_cmd(0x1b, LOAD.to_bytes(4, 'big'))
        port.write(frame)
        ok, got = radio.rom_ack(frame, 1.0)
        if not ok:
            raise radio.rom_error('start command not acknowledged', got)
        print('RAM start acknowledged; watching serial. Ctrl+C stops monitoring.', flush=True)
        port.timeout = 0.5
        logs = ROOT / 'experiments/ram-engine-data/logs'
        logs.mkdir(exist_ok=True)
        path = logs / (time.strftime('%Y%m%d-%H%M%S') + '.log')
        with path.open('xb') as log:
            print(f'Saving serial output to {path}', flush=True)
            captured = bytearray()
            deadline = time.monotonic() + 60
            while time.monotonic() < deadline:
                data = port.read(256)
                if data:
                    log.write(data)
                    log.flush()
                    print(data.decode('ascii', errors='replace'), end='', flush=True)
                    captured.extend(data)
                    if b'ENGINE DATA FAIL' in captured:
                        raise RuntimeError('engine data loader failed')
                    if b'ENGINE DATA FATAL' in captured:
                        raise RuntimeError('engine data loader fatal error')
                    if rom.ROM_HELLO in captured and b'DP10 RAM DISPLAY END' not in captured:
                        raise RuntimeError('radio returned to the boot ROM during the probe')
                    if b'DP10 RAM DISPLAY END' in captured:
                        if b'Pattern sent:' not in captured:
                            raise RuntimeError('probe ended before sending the pattern')
                        print('\nSerial test complete. Observe the screen before power-cycling.', flush=True)
                        return
            raise RuntimeError('timed out waiting for the display test end marker')

if __name__ == '__main__':
    try:
        main()
    except KeyboardInterrupt:
        print('\nStopped; power-cycle to return to installed firmware.')
    except (OSError, RuntimeError, rom.DumpError) as exc:
        print(f'stopped: {exc}', file=sys.stderr)
        sys.exit(1)
