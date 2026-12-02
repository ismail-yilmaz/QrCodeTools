#include "QrDraw.h"
#include <Painter/Painter.h>
#include <plugin/png/png.h>

namespace Upp {

Image QrCodeToImage(const QrCode& qr, Size sz, const QrCode::Style& style)
{
	if(!qr.IsValid() || sz.cx <= 0 || sz.cy <= 0)
		return Null;

	Size isz(clamp(sz.cx, 1, 16384), clamp(sz.cy, 1, 16384));
	int qz = clamp(style.quietzone, 0, 64);
	int total = qr.GetSize() + qz * 2;

	QrCode::Style st = style;
	st.pixelsize = 0;
	st.modulesize = 1;
	String svg = qr.ToSvg(st);
	if(svg.IsEmpty())
		return Null;

	ImagePainter sw(isz, MODE_ANTIALIASED);
	sw.Clear(RGBAZero());

	double side = min(isz.cx, isz.cy);
	sw.Translate((isz.cx - side) * 0.5, (isz.cy - side) * 0.5);
	sw.Scale(side / total);
	RenderSVG(sw, ~svg);
	return sw;
}

Image QrCodeToImage(const QrCode& qr, int pxsize, const QrCode::Style& style)
{
	return pxsize > 0 ? QrCodeToImage(qr, Size(pxsize, pxsize), style) : Null;
}

void PaintQrCode(Draw& w, const Rect& r, const QrCode& qr, const QrCode::Style& style)
{
	if(Image img = QrCodeToImage(qr, r.GetSize(), style); !IsNull(img))
		w.DrawImage(r.left, r.top, img);
}

void PaintQrCode(Draw& w, int x, int y, int cx, int cy, const QrCode& qr, const QrCode::Style& style)
{
	PaintQrCode(w, RectC(x, y, cx, cy), qr, style);
}

bool QrCodeToPng(Stream& out, const QrCode& qr, int pxsize, const QrCode::Style& style)
{
	if(pxsize <= 0 || out.IsError())
		return false;

	Image img = QrCodeToImage(qr, clamp(pxsize, 16, 16384), style);
	if(IsNull(img))
		return false;

	PNGEncoder().Save(out, img);
	out.Flush();
	return !out.IsError();
}

String QrCodeToPng(const QrCode& qr, int pxsize, const QrCode::Style& style)
{
	StringStream ss;
	return QrCodeToPng(ss, qr, pxsize, style) ? ss.GetResult() : String::GetVoid();
}


}