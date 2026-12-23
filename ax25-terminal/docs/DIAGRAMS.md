# AX.25 FSK Decoder - Technical Architecture Documentation

## Overview

This document describes the block diagrams and architecture of the AX.25 FSK decoder implementation. The system is designed as a modular, portable pipeline that can run on both embedded platforms (STM32F030) and host systems (x86-64 Linux).

## Generated Diagrams

### 1. Pipeline Diagram (`pipeline_diagram.svg` / `.png`)

**Purpose**: High-level signal flow showing the complete decoder pipeline

This diagram shows the overall architecture with major processing stages:

- **WAV File Input**: Audio file source (mono PCM, any sample rate 8-48 kHz)
- **libsndfile**: Platform-independent audio I/O library
- **Sample Buffer**: Accumulator for 64-sample processing blocks
- **Goertzel Filters**: Dual-frequency tone detector (1200 Hz mark, 2200 Hz space)
- **FSK Symbols**: Output of frequency detection (0 or 1)
- **NRZI Bit Decoder**: Convert symbols to bits using NRZI encoding
- **Frame Decoder**: Synchronization, bit stuffing removal, CRC calculation
- **Output & Statistics**: Decoded packets and performance metrics

**Audience**: Management, architects, portfolio reviewers - shows the big picture without implementation details.

---

### 2. Architecture Diagram (`architecture_diagram.svg` / `.png`)

**Purpose**: Detailed system architecture showing data structures and processing blocks

This diagram breaks down the pipeline into distinct layers:

**Input Layer:**
- libsndfile handling audio formats
- Float sample normalization
- Audio buffer management

**FSK Detection Layer:**
- Sample block accumulator (64 samples)
- Dual Goertzel filters (Mark @ 1200 Hz, Space @ 2200 Hz)
- Power comparison for symbol output

**Bit Decoder Layer:**
- NRZI state tracking (last symbol, last bit)
- Non-Return-to-Zero Inverted conversion
- Bit accumulation

**Frame Decoder Layer:**
- Frame state machine (SYNCING → IN_FRAME → COMPLETE)
- Sync detection (0x7E flag finding)
- Bit stuffing removal (skip bit after 5 consecutive 1s)
- Frame buffer accumulation
- CRC-CCITT calculation

**Output Layer:**
- Complete packet validation
- Statistics collection and reporting

**Color Coding:**
- Light blue: Portable C code (runs on host & target)
- Light cyan: Hardware stubs (host-specific)
- Light yellow: Data/State structures
- Light green: DSP processing

**Audience**: Developers, engineers - shows component interactions and data flow.

---

### 3. Signal Flow Diagram (`signal_flow_diagram.svg` / `.png`)

**Purpose**: Data transformation at each pipeline stage with concrete examples

This diagram is the most detailed, showing:

1. **Raw Audio**: Waveform data, float samples (-1.0 to +1.0)
2. **Sample Buffer**: Converted to 12-bit ADC range (0-4095)
3. **Goertzel Filters**: Power measurements for each frequency
4. **FSK Symbol Stream**: Sequence of mark/space symbols
5. **NRZI Bit Decoder**: Symbol-to-bit conversion using transition detection
6. **Decoded Bit Stream**: Raw bit sequence grouped into bytes
7. **Frame Sync**: Pattern matching for 0x7E start marker
8. **Frame Assembly**: Byte collection with bit stuffing removal
9. **CRC Validation**: FCS check using CRC-CCITT (poly 0x1021)
10. **Output**: Complete decoded packets with statistics

**Example Data Transformations:**
- WAV float `-0.5, 0.2, 0.8, 0.3` → ADC `2048, 2100, 2200, 1900`
- Mark power `150000` > Space power `25000` → Symbol `1`
- No symbol transition → Bit `1`; Symbol transition → Bit `0`
- Bit sequence `11001101` grouped → Byte `0xCD`
- Frame flag `01111110` recognized → Sync event triggered

**Audience**: Debugging, algorithm verification, educational - shows exact data transformations.

---

## Key Technical Parameters

| Parameter | Value | Notes |
|-----------|-------|-------|
| Sample Rate | 8-48 kHz | Flexible, typical 9600 Hz |
| Processing Block | 64 samples | = 6.67 ms at 9600 Hz |
| Mark Frequency | 1200 Hz | Binary 1 (FSK) |
| Space Frequency | 2200 Hz | Binary 0 (FSK) |
| Baud Rate | 1200 bits/sec | AX.25 standard |
| CRC Polynomial | 0x1021 | CRC-CCITT |
| Frame Sync | 0x7E | 01111110 in binary |
| Bit Stuffing | After 5×1s | Insert 0 to avoid false sync |
| ADC Range | 0-4095 | 12-bit representation |
| Audio Format | PCM (any) | Monophonic |

---

## Pipeline Stages in Detail

### Stage 1: Audio Input (libsndfile)
- Reads WAV files in any PCM format
- Handles sample rate conversion internally if needed
- Returns floating-point samples normalized to [-1.0, 1.0]

### Stage 2: Sample Conversion
- Converts float samples to 12-bit integer range (0-4095)
- Centers at 2048 for symmetry
- Formula: `adc_value = (float_sample + 1.0) * 2048`

### Stage 3: Block Accumulation
- Collects 64 samples per processing block
- Goertzel filters operate on fixed-size blocks
- Block period = 64 / sample_rate

### Stage 4: Frequency Detection (Goertzel)
- Two parallel IIR filters (1200 Hz and 2200 Hz)
- Calculates power at each frequency
- Compares magnitudes to determine symbol (0 or 1)
- Very efficient single-frequency detection

### Stage 5: NRZI Decoding
- Compares current symbol with previous symbol
- No transition (same) → bit value 1
- Transition (different) → bit value 0
- Maintains state: last_symbol, last_bit

### Stage 6: Frame Assembly
- Accumulates bits until 0x7E marker found (synchronization)
- Removes bit-stuffed zeros (inserted after 5 consecutive 1s)
- Collects complete frame between 0x7E markers

### Stage 7: CRC Calculation
- Calculates CRC-CCITT on frame payload
- Compares with received FCS (Frame Check Sequence)
- Determines frame validity

### Stage 8: Statistics Collection
- Counts frames found
- Tracks CRC pass/fail rates
- Logs mark/space tone detections
- Reports timing and performance metrics

---

## Code Organization

**Portable Core** (`src/`):
- `decoder.c`: Frame synchronization and bit stuffing
- `goertzel.c`: Frequency detection algorithm
- `tnc2.c`: AX.25 packet parsing

**Hardware Abstraction** (`test/` stubs):
- `serial_stub.c`: Output redirection to stdout
- `adc_stub.c`: Dummy ADC buffer
- `buttons_stub.c`: Input stub (not used)

**Host Test** (`test/`):
- `input-wav.c`: WAV file reader using libsndfile
- `Makefile-host`: Build configuration for x86 Linux

---

## Usage Example

```bash
# Build the host decoder
cd /home/steve/GITHUB/embedded/ax25-decoder
make -f test/Makefile-host

# Run on WAV file
./test/ax25-decoder-host input.wav

# Verbose output
./test/ax25-decoder-host input.wav -v
```

Expected output:
```
Processing: input.wav
Sample rate: 9600 Hz
Total samples: 34,432
Decoder blocks: 2,044
Mark detections: 902
Space detections: 1,142
Frames found: 5
Frames with valid CRC: 5
Success rate: 100%
```

---

## Portfolio Presentation Notes

**For Portfolio**:
1. **pipeline_diagram**: Use as executive summary slide
2. **architecture_diagram**: Show system design knowledge
3. **signal_flow_diagram**: Demonstrate algorithm understanding
4. Include real test results showing decoder working
5. Reference the Bell 202 FSK standard (1200/2200 Hz, 1200 baud)
6. Highlight portable architecture (100% reusable code across platforms)

**Key Points to Emphasize**:
- Efficient DSP (Goertzel filters instead of FFT)
- Cross-platform design (same code on embedded & host)
- Professional-grade audio I/O (libsndfile)
- Error detection (CRC-CCITT FCS validation)
- Clean modular architecture

---

## Diagram File Formats

Generated files in `/home/steve/GITHUB/embedded/ax25-decoder/docs/`:

| File | Format | Size | Use Case |
|------|--------|------|----------|
| pipeline_diagram.gv | Graphviz source | 2.6 KB | Version control |
| pipeline_diagram.svg | Scalable vector | 12 KB | Web/documents |
| pipeline_diagram.png | Raster image | 87 KB | Presentations |
| architecture_diagram.gv | Graphviz source | - | Version control |
| architecture_diagram.svg | Scalable vector | 18 KB | Web/documents |
| architecture_diagram.png | Raster image | 137 KB | Presentations |
| signal_flow_diagram.gv | Graphviz source | - | Version control |
| signal_flow_diagram.svg | Scalable vector | 9.3 KB | Web/documents |
| signal_flow_diagram.png | Raster image | 49 KB | Presentations |

---

## Regenerating Diagrams

If you update the `.gv` files, regenerate with:

```bash
cd /home/steve/GITHUB/embedded/ax25-decoder/docs
dot -Tsvg pipeline_diagram.gv -o pipeline_diagram.svg
dot -Tpng pipeline_diagram.gv -o pipeline_diagram.png
```

All three Graphviz files are included for version control and future modifications.

---

**Last Updated**: 2026-07-30  
**Diagram Generator**: Graphviz (dot)  
**Implementation Language**: C (ISO C99)  
**Target Platforms**: STM32F030, x86-64 Linux (Host)
