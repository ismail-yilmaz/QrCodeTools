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