#ifndef _Upp_QrCode_h_
#define _Upp_QrCode_h_

#include <Core/Core.h>

namespace Upp {

class QrCode : Moveable<QrCode> {
public:
	enum EccLevel {
		ECC_L = 0,
		ECC_M = 1,
		ECC_Q = 2,
		ECC_H = 3
	};

	enum class Shape {
		Square,
		Round,
		Dots
	};

	struct Style {
		Color ink;
		Color paper;
		bool  transparent;
		int   quietzone;
		int   modulesize;
		int   pixelsize;
		Shape shape;
		Style();
	};

	QrCode();
	QrCode(const QrCode& s);
	QrCode& operator=(const QrCode& s);
	QrCode(QrCode&&) = default;
	QrCode& operator=(QrCode&&) = default;

	void     Clear();
	bool     Encode(const String& text, EccLevel ecc = ECC_M);

	bool     IsValid() const                   { return size > 0 && version >= 1 && version <= 40; }
	explicit operator bool() const             { return IsValid(); }
	
	int      GetVersion() const                { return version; }

	int      GetSize() const                   { return size; }

	bool     GetModule(int x, int y) const;
	bool     operator()(int x, int y) const    { return GetModule(x, y); }

	bool WriteSvg(Stream& out, const Style& style = Style()) const;
	String ToSvg(const Style& style = Style()) const;

	static int GetMaxCapacity(EccLevel ecc = ECC_M);

private:
	int version;
	int size;
	Bits modules;
};
}

#endif