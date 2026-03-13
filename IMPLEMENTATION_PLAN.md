# NI Instrument Plot Application — Qt 5.14.2 + QCustomPlot + VISA

A C++ desktop application for controlling NI instruments (Spectrum Analyzer & Network Analyzer) via the VISA library, with real-time plotting using QCustomPlot inside a Qt 5.14.2 Widgets application.

## User Review Required

> [!IMPORTANT]
> **VISA Library Path**: The plan assumes NI-VISA is installed at the default location `C:\Program Files\IVF\VISA\Win64`. Please confirm or provide your NI-VISA installation path.

> [!IMPORTANT]
> **QCustomPlot Source**: We will download `qcustomplot.h` and `qcustomplot.cpp` (v2.1.1) and include them directly in the project. Confirm this is acceptable.

> [!WARNING]
> **Instrument Models**: The SCPI commands used will be generic/Keysight-compatible. If you use specific instrument models (e.g., Keysight N9010A, Rohde & Schwarz FSW, etc.), please share the model names so we can tailor the commands.

---

## Architecture Overview

```
┌──────────────────────────────────────────────────┐
│                  MainWindow                       │
│  ┌────────────┐  ┌────────────────────────────┐  │
│  │ Instrument │  │       Tab Widget            │  │
│  │ Connection │  │  ┌──────────┐ ┌──────────┐ │  │
│  │   Panel    │  │  │ Spectrum │ │ Network  │ │  │
│  │            │  │  │ Analyzer │ │ Analyzer │ │  │
│  │ • VISA Addr│  │  │   Tab    │ │   Tab    │ │  │
│  │ • Connect  │  │  │          │ │          │ │  │
│  │ • Status   │  │  │ Params + │ │ Params + │ │  │
│  │            │  │  │  Plot    │ │  Plot    │ │  │
│  └────────────┘  │  └──────────┘ └──────────┘ │  │
│                  └────────────────────────────────┘│
│  ┌────────────────────────────────────────────┐   │
│  │          Status Bar + Log Panel            │   │
│  └────────────────────────────────────────────┘   │
└──────────────────────────────────────────────────┘
```

---

## Proposed Changes

### Project Setup

#### [NEW] [NI_Inst_Plot.pro](file:///d:/NI_Inst_Plot/NI_Inst_Plot.pro)
Qt project file configuring:
- `QT += core gui widgets printsupport`
- Include QCustomPlot source files
- Link NI-VISA library (`visa32.lib` / `visa64.lib`)
- C++17 standard
- VISA include/lib paths

#### [NEW] [main.cpp](file:///d:/NI_Inst_Plot/main.cpp)
Application entry point — creates `QApplication`, instantiates `MainWindow`, applies dark stylesheet, shows maximized.

---

### VISA Communication Layer

#### [NEW] [visamanager.h](file:///d:/NI_Inst_Plot/visamanager.h)
#### [NEW] [visamanager.cpp](file:///d:/NI_Inst_Plot/visamanager.cpp)

Singleton-style wrapper around the NI-VISA C API:
- `openSession(resourceString)` — Opens VISA resource manager + instrument session
- `closeSession()` — Closes session
- `write(command)` — Sends SCPI command string
- `query(command)` — Sends command + reads response
- `readBinaryData()` — Reads binary trace data blocks
- `isConnected()` — Connection status
- `getLastError()` — Error message
- Emits Qt signals: `connected()`, `disconnected()`, `errorOccurred(QString)`

---

### Spectrum Analyzer Module

#### [NEW] [spectrumanalyzerwidget.h](file:///d:/NI_Inst_Plot/spectrumanalyzerwidget.h)
#### [NEW] [spectrumanalyzerwidget.cpp](file:///d:/NI_Inst_Plot/spectrumanalyzerwidget.cpp)

**User Input Parameters:**
| Parameter | Type | Default | SCPI Command |
|---|---|---|---|
| Center Frequency (MHz) | Double | 1000 | `:SENS:FREQ:CENT` |
| Span (MHz) | Double | 100 | `:SENS:FREQ:SPAN` |
| Start Frequency (MHz) | Double | 950 | `:SENS:FREQ:STAR` |
| Stop Frequency (MHz) | Double | 1050 | `:SENS:FREQ:STOP` |
| Reference Level (dBm) | Double | 0 | `:DISP:WIND:TRAC:Y:RLEV` |
| Resolution BW (kHz) | Double | Auto | `:SENS:BAND:RES` |
| Video BW (kHz) | Double | Auto | `:SENS:BAND:VID` |
| Sweep Points | Int | 1001 | `:SENS:SWE:POIN` |
| Attenuation (dB) | Double | Auto | `:SENS:POW:ATT` |
| Sweep Mode | Combo | Single/Continuous | `:INIT:CONT` |

**Plot Features:**
- Frequency (MHz) on X-axis, Amplitude (dBm) on Y-axis
- Dark-themed plot with green trace
- Peak marker detection & display
- Mouse-based zoom & pan
- Crosshair cursor with readout

---

### Network Analyzer Module

#### [NEW] [networkanalyzerwidget.h](file:///d:/NI_Inst_Plot/networkanalyzerwidget.h)
#### [NEW] [networkanalyzerwidget.cpp](file:///d:/NI_Inst_Plot/networkanalyzerwidget.cpp)

**User Input Parameters:**
| Parameter | Type | Default | SCPI Command |
|---|---|---|---|
| Start Frequency (MHz) | Double | 100 | `:SENS:FREQ:STAR` |
| Stop Frequency (MHz) | Double | 6000 | `:SENS:FREQ:STOP` |
| Number of Points | Int | 201 | `:SENS:SWE:POIN` |
| IF Bandwidth (Hz) | Double | 1000 | `:SENS:BAND` |
| Power Level (dBm) | Double | -10 | `:SOUR:POW` |
| S-Parameter | Combo | S11/S21/S12/S22 | `:CALC:PAR:DEF` |
| Format | Combo | LogMag/Phase/Smith/VSWR | `:CALC:FORM` |
| Sweep Type | Combo | Linear/Log | `:SENS:SWE:TYPE` |

**Plot Features:**
- Frequency (MHz) on X-axis
- Magnitude (dB) and Phase (°) on dual Y-axes (or Smith chart for S11)
- Multiple S-parameter traces with legend
- Marker readout
- Reference line / limit line support

---

### Main Window

#### [NEW] [mainwindow.h](file:///d:/NI_Inst_Plot/mainwindow.h)
#### [NEW] [mainwindow.cpp](file:///d:/NI_Inst_Plot/mainwindow.cpp)
#### [NEW] [mainwindow.ui](file:///d:/NI_Inst_Plot/mainwindow.ui)

- **Connection Panel (top-left):** VISA resource string input, Connect/Disconnect buttons, connection LED indicator
- **Tab Widget (center):** Spectrum Analyzer tab + Network Analyzer tab
- **Log Panel (bottom):** Scrollable log of SCPI commands sent/received
- **Menu Bar:** File (Export CSV/PNG, Exit), Instrument (Identify *IDN?, Reset *RST), Help (About)
- **Status Bar:** Connection status, instrument model, last measurement time

---

### Styling & Resources

#### [NEW] [resources.qrc](file:///d:/NI_Inst_Plot/resources.qrc)
#### [NEW] [styles/darktheme.qss](file:///d:/NI_Inst_Plot/styles/darktheme.qss)

Professional dark theme with:
- Dark background (#1e1e2e), accent colors (cyan #00d4ff, green #00ff88)
- Styled buttons, group boxes, tab widgets, spin boxes
- Custom scrollbar styling

---

### QCustomPlot Integration

#### [NEW] [qcustomplot.h](file:///d:/NI_Inst_Plot/qcustomplot.h)
#### [NEW] [qcustomplot.cpp](file:///d:/NI_Inst_Plot/qcustomplot.cpp)

Downloaded from qcustomplot.com (v2.1.1) — added directly to the project. No modifications.

---

## File Tree Summary

```
d:\NI_Inst_Plot\
├── NI_Inst_Plot.pro
├── main.cpp
├── mainwindow.h / .cpp / .ui
├── visamanager.h / .cpp
├── spectrumanalyzerwidget.h / .cpp
├── networkanalyzerwidget.h / .cpp
├── qcustomplot.h / .cpp          (3rd party)
├── resources.qrc
└── styles/
    └── darktheme.qss
```

---

## Verification Plan

### Build Verification
1. Open `NI_Inst_Plot.pro` in Qt Creator 5.14.2
2. Run `qmake` followed by `make` (or `nmake` / `jom` on Windows with MSVC)
3. Confirm zero compilation errors

### UI Verification (Manual — No Instrument Required)
1. Launch the app — confirm dark theme loads, tabs are visible
2. In the Connection panel, enter any VISA address and click "Connect" — confirm error handling works (graceful message if no instrument)
3. Switch between Spectrum Analyzer and Network Analyzer tabs
4. Adjust all parameter inputs and confirm UI updates
5. Click "Single Sweep" — confirm it attempts VISA communication and logs the SCPI commands
6. Verify plot area renders with axis labels and grid

### Instrument Verification (Manual — Requires Connected Instrument)
1. Connect a spectrum analyzer via GPIB/USB/LAN
2. Enter the correct VISA resource string (e.g., `TCPIP::192.168.1.10::inst0::INSTR`)
3. Click Connect — confirm `*IDN?` response appears in log
4. Set frequency parameters and click "Sweep" — confirm trace plots on the graph
5. Repeat for network analyzer

> [!TIP]
> If no physical instrument is available, the app will include a **Demo Mode** that generates simulated spectrum/network data for testing the UI and plotting without a real instrument.
