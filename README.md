# QrCodeTools for U++

A modular, ISO/IEC 18004 compliant QR Code encoder and rendering suite built natively for the [U++](https://www.ultimatepp.org) framework.

The nest includes a headless encoder package (`QrCode`), a raster and GUI rendering package (`QrDraw`), and a desktop example application (`QrCodeGenerator`).

## Packages

| Package | Role |
| --- | --- |
| **`QrCode`** | Headless ISO/IEC 18004 QR Code encoder and vector SVG exporter. Suitable for servers, CLI tools, and services without GUI dependencies. |
| **`QrDraw`** | Anti-aliased raster rendering onto any U++ `Draw` surface, `Image` generation with alpha transparency, and PNG export. |
| **`QrCodeGenerator`** | Example desktop GUI application demonstrating live QR code preview, style presets, clipboard integration, and PNG/SVG export. |
| **`QrCodeHeadless`** | A headless QR Code generator example, using QrCode and QrDraw |

## Key Features

* **Headless Core + Raster Separation:** Use `QrCode` on its own for pure-logic encoding and SVG output, or pull in `QrDraw` when you need `Draw`, `Image`, or PNG rendering.
* **Full ISO/IEC 18004 Coverage:** Encodes arbitrary UTF-8 or binary byte payloads across all 40 symbol versions ($21\times21$ to $177\times177$ modules) and all four error correction levels (`ECC_L`, `ECC_M`, `ECC_Q`, `ECC_H`).
* **Unified Styling (`QrCode::Style`):** Share a single style configuration across both SVG and raster/PNG output, supporting `Shape::Square`, `Shape::Round`, and `Shape::Dots`, custom foreground/background `Color` values, quiet-zone sizing, and transparent backgrounds.
* **Clean Vector & Raster Output:** Generates crisp vector SVGs for print and scaling, alongside anti-aliased `Image` and PNG exports with full alpha channel support.

## Example Code

```cpp
#include <QrDraw/QrDraw.h>

using namespace Upp;

CONSOLE_APP_MAIN
{
	QrCode qr;
	if(qr.Encode("https://www.ultimatepp.org")) {
		String path = GetTempFileName() + ".png";
		if(String png = QrCodeToPng(qr, 512); !IsNull(png) && SaveFile(path, png))
			LaunchWebBrowser(path);
	}
}
```

### Screenshot (GUI example)

<img width="742" height="727" alt="Ekran Görüntüsü 2026-12-02 21-43-15" src="https://github.com/user-attachments/assets/2d079b51-5a4e-4f8b-8b49-15cbbc584d22" />


