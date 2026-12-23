# AX.25 Decoder - Diagram Quick Reference

## Three Diagrams for Three Audiences

| Diagram | Best For | Key Details |
|---------|----------|-------------|
| **pipeline_diagram** | Portfolio cover page, high-level overview | Shows 10 main processing stages, audio I/O, final output |
| **architecture_diagram** | Technical deep-dive, system design | Shows data structures, state machines, layer organization |
| **signal_flow_diagram** | Algorithm verification, debugging | Shows concrete data examples at each transformation stage |

---

## Diagram File Locations

All diagrams are in: `/home/steve/GITHUB/embedded/ax25-decoder/docs/`

**Available formats for each diagram:**
- `.gv` - Graphviz source (version control, editable)
- `.svg` - Scalable vector (web, presentations, infinite zoom)
- `.png` - Raster image (previews, email, documents)

---

## Quick Data Flow Summary

```
WAV File
    ↓
libsndfile (float samples)
    ↓
Sample Buffer (64 samples)
    ↓
Goertzel Filters (1200/2200 Hz)
    ↓
FSK Symbols (0 or 1)
    ↓
NRZI Bit Decoder
    ↓
Decoded Bits (0 or 1)
    ↓
Frame Decoder (find 0x7E)
    ↓
CRC Validation (FCS check)
    ↓
Complete Packets + Statistics
```

---

## Key Frequencies & Timings

- **Mark (1)**: 1200 Hz
- **Space (0)**: 2200 Hz  
- **Sample Rate**: 9600 Hz (typical)
- **Block Size**: 64 samples = 6.67 ms
- **Baud Rate**: 1200 bits/second
- **Frame Flag**: 0x7E (01111110)

---

## Color Coding in Architecture Diagram

- 🔵 Light Blue: Portable code (host & embedded)
- 🔵 Light Cyan: Hardware stubs (host-only)
- 🟡 Light Yellow: Data/State
- 🟢 Light Green: DSP Processing

---

## For Portfolio

**Use this sequence:**
1. Show **pipeline_diagram** as overview
2. Explain with **architecture_diagram** 
3. Deep-dive with **signal_flow_diagram**
4. Reference actual working decoder executable
5. Show test results (5 frames found, 100% CRC valid)

---

## Regenerate Diagrams

```bash
cd /home/steve/GITHUB/embedded/ax25-decoder/docs

# Regenerate all
for f in *.gv; do
    dot -Tsvg "$f" -o "${f%.gv}.svg"
    dot -Tpng "$f" -o "${f%.gv}.png"
done
```

---

## Technical Specs

| Aspect | Value |
|--------|-------|
| FSK Standard | Bell 202 (1200/2200 Hz) |
| Encoding | NRZI (Non-Return-to-Zero Inverted) |
| Error Check | CRC-CCITT (poly 0x1021) |
| Bit Stuffing | Insert 0 after 5 consecutive 1s |
| Frame Sync | Look for 0x7E marker |
| Implementation | Portable C99 |
| Platforms | STM32F030 (embedded), x86-64 Linux (host) |

---

## References

- [README-HOST.md](../README-HOST.md) - Usage and architecture guide
- [DIAGRAMS.md](./DIAGRAMS.md) - Detailed diagram documentation
- `/home/steve/GITHUB/embedded/ax25-decoder/` - Project root

---

Generated with Graphviz | July 2026
