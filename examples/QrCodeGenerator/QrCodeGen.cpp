#include "QrCodeGen.h"

using namespace Upp;

QrGenWindow::QrGenWindow()
{
	CtrlLayout(*this, t_("QR Code Generator"));
	CenterScreen();

	valid = false;

	presetdrop.Add(0, t_("Web Link (URL)"));
	presetdrop.Add(1, t_("Wi-Fi Network"));
	presetdrop.Add(2, t_("Email Message"));
	presetdrop.Add(3, t_("Phone Number"));
	presetdrop.Add(4, t_("Plain Text"));
	presetdrop.SetIndex(0);
	presetdrop.WhenAction = [=] { ApplyTemplate(presetdrop.GetIndex()); };

	helpbtn.WhenAction = [=] { ShowAbout(); };

	inputedit <<= "https://www.ultimatepp.org";
	inputedit.WhenAction = [=] { RebuildQr(); };

	eccdrop.Add(QrCode::ECC_L, t_("L (7%)"));
	eccdrop.Add(QrCode::ECC_M, t_("M (15%)"));
	eccdrop.Add(QrCode::ECC_Q, t_("Q (25%)"));
	eccdrop.Add(QrCode::ECC_H, t_("H (30%)"));
	eccdrop.SetIndex(QrCode::ECC_M);
	eccdrop.WhenAction = [=] { RebuildQr(); };

	shapedrop.Add((int)QrCode::Shape::Square, t_("Square"));
	shapedrop.Add((int)QrCode::Shape::Round, t_("Rounded"));
	shapedrop.Add((int)QrCode::Shape::Dots, t_("Dots"));
	shapedrop.SetIndex(0);
	shapedrop.WhenAction = [=] { SyncStyle(); };

	themedrop.Add(0, t_("Classic (Black / White)"));
	themedrop.Add(1, t_("Transparent (Black)"));
	themedrop.Add(2, t_("Transparent (White)"));
	themedrop.Add(3, t_("Dark Theme (Light / Dark)"));
	themedrop.Add(4, t_("Navy / White"));
	themedrop.SetIndex(0);
	themedrop.WhenAction = [=] { SyncStyle(); };

	resedit.MinMax(128, 8192);
	resedit.SetInc(256) <<= 2048;
	for(int sz : { 512, 1024, 2048, 4096 })
		resedit.AddList(sz);

	copypngbtn.WhenAction = [=] { CopyPng(); };
	copysvgbtn.WhenAction = [=] { CopySvg(); };
	savepngbtn.WhenAction = [=] { SavePng(); };
	savesvgbtn.WhenAction = [=] { SaveSvg(); };

	SyncStyle();
	RebuildQr();
}

Size QrGenWindow::GetMinSize() const
{
	return Size(Zx(576), Zy(460));
}

void QrGenWindow::Layout()
{
	WithQrGenLayout<TopWindow>::Layout();
	UpdatePreview();
}

void QrGenWindow::ApplyTemplate(int idx)
{
	static const char* const Templates[] = {
		"https://www.ultimatepp.org",
		"WIFI:T:WPA;S:NetworkName;P:Password123;;",
		"mailto:name@example.com?subject=Hello",
		"tel:+15551234567",
		"Hello, World!"
	};
	if(idx >= 0 && idx < __countof(Templates)) {
		inputedit <<= Templates[idx];
		inputedit.SetFocus();
		inputedit.SelectAll();
		RebuildQr();
	}
}

void QrGenWindow::SyncStyle()
{
	style.shape = (QrCode::Shape)(int)~shapedrop;
	style.transparent = false;
	switch((int)~themedrop) {
	case 0:
		style.ink = Color(18, 20, 24);
		style.paper = White();
		break;
	case 1:
		style.ink = Color(18, 20, 24);
		style.paper = White();
		style.transparent = true;
		break;
	case 2:
		style.ink = Color(245, 246, 248);
		style.paper = Color(24, 25, 28);
		style.transparent = true;
		break;
	case 3:
		style.ink = Color(242, 244, 248);
		style.paper = Color(24, 25, 28);
		break;
	case 4:
		style.ink = Color(22, 56, 118);
		style.paper = White();
		break;
	}
	UpdatePreview();
}

void QrGenWindow::UpdatePreview()
{
	Size sz = preview.GetSize();
	preview.SetImage(QrCodeToImage(qr, min(sz.cx, sz.cy) - Zy(16), style));
}

void QrGenWindow::RebuildQr()
{
	String txt = ~inputedit;
	QrCode::EccLevel ecc = (QrCode::EccLevel)(int)~eccdrop;
	int bytes = txt.GetCount();

	if(bytes == 0) {
		qr.Clear();
		valid = false;
		statuslbl.SetInk(SColorDisabled());
		statuslbl.SetLabel(t_("Enter text or URL to generate a QR code"));
		bytelbl.SetLabel(t_("0 bytes"));
	}
	else
	if(!qr.Encode(txt, ecc)) {
		valid = false;
		statuslbl.SetInk(SRed());
		statuslbl.SetLabel(t_("Text is too long for the selected error correction level"));
		bytelbl.SetLabel(Format(t_("%d bytes (capacity exceeded)"), bytes));
	}
	else {
		valid = true;
		statuslbl.SetInk(SColorDisabled());
		statuslbl.SetLabel(Format(t_("Version %d  (%d×%d modules)  •  %d bytes"),
		                          qr.GetVersion(), qr.GetSize(), qr.GetSize(), bytes));
		bytelbl.SetLabel(Format(t_("%d bytes"), bytes));
	}

	copypngbtn.Enable(valid);
	copysvgbtn.Enable(valid);
	savepngbtn.Enable(valid);
	savesvgbtn.Enable(valid);
	UpdatePreview();
}

int QrGenWindow::GetExportPx() const
{
	return clamp(Nvl((int)~resedit, 2048), 128, 8192);
}

QrCode::Style QrGenWindow::GetSvgStyle() const
{
	QrCode::Style s = style;
	s.pixelsize = GetExportPx();
	return s;
}

void QrGenWindow::FlashButton(Button& btn, const char* done, const char* orig, int id)
{
	btn.SetLabel(done);
	KillTimeCallback(id);
	SetTimeCallback(1200, [&btn, orig] { btn.SetLabel(orig); }, id);
}

void QrGenWindow::CopyPng()
{
	if(!valid)
		return;
	if(Image img = QrCodeToImage(qr, GetExportPx(), style); !IsNull(img)) {
		WriteClipboardImage(img);
		FlashButton(copypngbtn, t_("Copied"), t_("Copy PNG"), 1);
	}
}

void QrGenWindow::CopySvg()
{
	if(!valid)
		return;
	if(String svg = qr.ToSvg(GetSvgStyle()); !IsNull(svg)) {
		WriteClipboardText(svg);
		FlashButton(copysvgbtn, t_("Copied"), t_("Copy SVG"), 2);
	}
}

void QrGenWindow::SavePng()
{
	if(!valid)
		return;
	fs.ClearTypes();
	fs.Type(t_("PNG Image (*.png)"), "*.png");
	fs.DefaultExt("png");
	fs <<= "qr-code.png";
	if(!fs.ExecuteSaveAs(t_("Save PNG")))
		return;
	if(String png = QrCodeToPng(qr, GetExportPx(), style); !IsNull(png) && SaveFile(~fs, png))
		FlashButton(savepngbtn, t_("Saved"), t_("Save PNG"), 3);
}

void QrGenWindow::SaveSvg()
{
	if(!valid)
		return;
	fs.ClearTypes();
	fs.Type(t_("SVG Vector (*.svg)"), "*.svg");
	fs.DefaultExt("svg");
	fs <<= "qr-code.svg";
	if(!fs.ExecuteSaveAs(t_("Save SVG")))
		return;
	if(String svg = qr.ToSvg(GetSvgStyle()); !IsNull(svg) && SaveFile(~fs, svg))
		FlashButton(savesvgbtn, t_("Saved"), t_("Save SVG"), 4);
}

void QrGenWindow::ShowAbout()
{
	String qtf;
	qtf << "[= [* " << DeQtf(t_("QR Code Generator")) << "]&]"
	    << "[=* &]"
	    << "[= " << DeQtf(t_("ISO/IEC 18004 compliant, high-resolution PNG and SVG QR code generator.")) << "&]"
	    << "[0 &]"
	    << "[= [2 © 2019-2026, ][^https`:`/`/www`.github`.com`/ismail`-yilmaz^2 İsmail Yılmaz]&]"
	    << "[= [2 " << DeQtf(t_("All rights reserved.")) << "]&]"
	    << "[0 &]"
	    << "[= [1 " << DeQtf(t_("Built with ")) << "][^https`:`/`/www`.ultimatepp`.org^1 U`+`+][1 .]&]"
	    << "[ ]";
	PromptOK(~qtf);
}

GUI_APP_MAIN
{
	QrGenWindow().Run();
}