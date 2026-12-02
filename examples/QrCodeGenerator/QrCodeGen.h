#ifndef _QrGen_QrGen_h_
#define _QrGen_QrGen_h_

#include <CtrlLib/CtrlLib.h>
#include <QrDraw/QrDraw.h>

#define LAYOUTFILE <examples/QrCodeGenerator/QrCodeGen.lay>
#include <CtrlCore/lay.h>


namespace Upp {

class QrGenWindow : public WithQrGenLayout<TopWindow> {
public:
	QrCode        qr;
	QrCode::Style style;
	bool          valid;
	FileSel       fs;

	QrGenWindow();

    Size          GetMinSize() const override;
	void          Layout() override;
	
	void          ApplyTemplate(int idx);
	void          SyncStyle();
	void          UpdatePreview();
	void          RebuildQr();
	int           GetExportPx() const;
	QrCode::Style GetSvgStyle() const;
	void          FlashButton(Button& btn, const char* done, const char* orig, int id);
	void          CopyPng();
	void          CopySvg();
	void          SavePng();
	void          SaveSvg();

	static void   ShowAbout();
};

}

#endif