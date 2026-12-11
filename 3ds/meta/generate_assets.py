#!/usr/bin/env python3
"""Generate original, lightweight metadata artwork for the VirtuaLuma CIA build.

Uses only Python's standard library so CI does not need Pillow or other packages.
"""
from math import sin, pi, exp
from pathlib import Path
import struct
import wave
import zlib

OUT = Path(__file__).resolve().parent
OUT.mkdir(parents=True, exist_ok=True)


def png_chunk(kind: bytes, data: bytes) -> bytes:
    payload = kind + data
    return struct.pack(">I", len(data)) + payload + struct.pack(">I", zlib.crc32(payload) & 0xffffffff)


def write_png(path: Path, width: int, height: int, pixels: bytearray) -> None:
    rows = bytearray()
    stride = width * 3
    for y in range(height):
        rows.append(0)  # PNG filter: None
        rows.extend(pixels[y * stride:(y + 1) * stride])
    data = b"\x89PNG\r\n\x1a\n"
    data += png_chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, 2, 0, 0, 0))
    data += png_chunk(b"IDAT", zlib.compress(bytes(rows), 9))
    data += png_chunk(b"IEND", b"")
    path.write_bytes(data)


def make_art(width: int, height: int, icon: bool = False) -> bytearray:
    pixels = bytearray(width * height * 3)

    def put(x: int, y: int, color: tuple[int, int, int]) -> None:
        if 0 <= x < width and 0 <= y < height:
            i = (y * width + x) * 3
            pixels[i:i + 3] = bytes(color)

    # Deep navy-to-indigo background with a restrained cyan glow.
    for y in range(height):
        for x in range(width):
            t = x / max(1, width - 1)
            glow = max(0.0, 1.0 - abs(x - width * 0.5) / (width * 0.62))
            glow *= max(0.0, 1.0 - abs(y - height * 0.48) / (height * 0.85))
            put(x, y, (
                int(8 + 8 * t + 8 * glow),
                int(13 + 10 * t + 34 * glow),
                int(31 + 24 * t + 48 * glow),
            ))

    def line(x0: int, y0: int, x1: int, y1: int, thickness: int, color):
        dx, dy = x1 - x0, y1 - y0
        steps = max(abs(dx), abs(dy), 1)
        for n in range(steps + 1):
            x = round(x0 + dx * n / steps)
            y = round(y0 + dy * n / steps)
            radius = thickness // 2
            for oy in range(-radius, radius + 1):
                for ox in range(-radius, radius + 1):
                    if ox * ox + oy * oy <= radius * radius + 1:
                        put(x + ox, y + oy, color)

    # A clean geometric V mark, not a copy of any existing console logo.
    if icon:
        scale = min(width, height)
        line(width // 2 - 13, height // 2 - 13, width // 2, height // 2 + 14, 7, (75, 226, 238))
        line(width // 2, height // 2 + 14, width // 2 + 13, height // 2 - 13, 7, (118, 177, 255))
        line(8, height - 8, width - 8, height - 8, 2, (50, 105, 150))
    else:
        # Thin framing lines and a bright central V.
        line(18, 18, width - 18, 18, 2, (40, 100, 145))
        line(18, height - 18, width - 18, height - 18, 2, (40, 100, 145))
        line(width // 2 - 34, 34, width // 2, height - 34, 11, (68, 213, 230))
        line(width // 2, height - 34, width // 2 + 34, 34, 11, (105, 163, 255))
        line(width // 2 - 52, height // 2 + 24, width // 2 + 52, height // 2 + 24, 2, (49, 126, 174))
    return pixels


write_png(OUT / "icon.png", 48, 48, make_art(48, 48, icon=True))
write_png(OUT / "banner.png", 256, 128, make_art(256, 128))

# A short original two-note chime for the HOME Menu banner.
sample_rate = 22050
duration = 2.0
frames = int(sample_rate * duration)
with wave.open(str(OUT / "banner.wav"), "wb") as audio:
    audio.setnchannels(1)
    audio.setsampwidth(2)
    audio.setframerate(sample_rate)
    pcm = bytearray()
    for n in range(frames):
        t = n / sample_rate
        if t < 0.65:
            freq = 523.25
            local_t = t
            amp = exp(-4.0 * local_t)
        elif t < 1.35:
            freq = 659.25
            local_t = t - 0.65
            amp = 0.58 * exp(-4.5 * local_t)
        else:
            freq = 783.99
            local_t = t - 1.35
            amp = 0.28 * exp(-7.0 * local_t)
        sample = int(9000 * amp * sin(2 * pi * freq * t))
        pcm.extend(struct.pack("<h", sample))
    audio.writeframes(pcm)

print("Generated icon.png, banner.png and banner.wav")
