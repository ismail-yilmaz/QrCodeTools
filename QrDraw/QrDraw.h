#ifndef _Upp_QrDraw_h_
#define _Upp_QrDraw_h_

#include <QrCode/QrCode.h>
#include <Draw/Draw.h>

namespace Upp {

void   PaintQrCode(Draw& w, const Rect& r, const QrCode& qr, const QrCode::Style& style = QrCode::Style());
void   PaintQrCode(Draw& w, int x, int y, int cx, int cy, const QrCode& qr, const QrCode::Style& style = QrCode::Style());

Image  QrCodeToImage(const QrCode& qr, Size sz, const QrCode::Style& style = QrCode::Style());
Image  QrCodeToImage(const QrCode& qr, int pxsize = 512, const QrCode::Style& style = QrCode::Style());

bool   QrCodeToPng(Stream& out, const QrCode& qr, int pxsize = 512, const QrCode::Style& style = QrCode::Style());
String QrCodeToPng(const QrCode& qr, int pxsize = 512, const QrCode::Style& style = QrCode::Style());

}

#endif