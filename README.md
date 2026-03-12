# NI Instrument Control Application

A Qt 5.14.2 C++ application for controlling Spectrum Analyzers and Network Analyzers via VISA with real-time plotting using QCustomPlot.

## Features

- Support for Spectrum Analyzers and Network Analyzers
- Standard SCPI command compatibility (Keysight, R&S, Anritsu, etc.)
- 7-page wizard workflow for guided measurements
- Real-time plotting with QCustomPlot
- Multiple plot types: Magnitude/Frequency, Smith Chart, Phase
- Export data to CSV and images to PNG/SVG

## Requirements

### Software

- Qt 5.14.2 or later
- NI-VISA driver (latest version)
- C++17 compatible compiler
- qmake or CMake

### Hardware

- VISA-compatible instrument (Spectrum Analyzer or Network Analyzer)
- Network connection (TCPIP) or GPIB interface

## Building

### Prerequisites

1. Install Qt 5.14.2 from https://www.qt.io/download
2. Install NI-VISA from https://www.ni.com/en-us/support/downloads/drivers/download.ni-visa.html
3. Ensure Qt bin directory is in PATH

### Compilation with qmake

```bash
cd D:/NI_Inst_Plot
qmake NI_Inst_Plot.pro
make  # or nmake on Windows with MSVC
# or
mingw32-make  # with MinGW
```

### Compilation with Qt Creator

1. Open `NI_Inst_Plot.pro` in Qt Creator
2. Configure project with correct Qt kit
3. Build and Run

## Usage

### Connection

1. Launch the application
2. Select **File > New Measurement**
3. Choose instrument type (Spectrum Analyzer or Network Analyzer)
4. Enter VISA address (e.g., `TCPIP0::192.168.1.100::inst0`)
5. Click **Connect**

### Configuration

Follow the wizard pages to configure:
- **Frequency**: Start/Stop frequency, number of points
- **Amplitude**: Reference level, attenuation, scale
- **Resolution**: RBW, VBW, detector type
- **Trigger**: Trigger mode and level

### Measurement

1. Click **Start Sweep** to begin measurement
2. View real-time plot as data is acquired
3. Wait for sweep completion or abort if needed

### Export

1. Specify CSV file path for data export
2. Specify image file path for plot export
3. Click **Save Files**

## VISA Address Formats

| Connection Type | Format |
|-----------------|--------|
| TCPIP | `TCPIP0::192.168.1.100::inst0` |
| GPIB | `GPIB0::1::INSTR` |
| USB | `USB0::0x1234::0x5678::INSTR` |
| Serial | `ASRL3::INSTR` |

## Project Structure

```
src/
├── main.cpp                  # Application entry
├── core/
│   ├── models/               # Data structures
│   └── controllers/          # Business logic
├── instrument/               # VISA/SCPI layer
├── visa/                     # VISA session management
└── ui/
    ├── mainwindow.cpp        # Main window
    ├── wizard/               # Wizard pages
    └── plots/                # Plot widgets
```

## License

MIT License

## Contributing

Contributions welcome! Please open issues for bugs and feature requests.
# NI Instrument Control Application
