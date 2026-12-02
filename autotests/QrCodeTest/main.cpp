#include <Core/Core.h>
#include <QrCode/QrCode.h>

using namespace Upp;

#define CHECKQR(expr) \
	do { \
		if(!(expr)) { \
			LOG(Format("TEST FAILED at line %d: %s", __LINE__, #expr)); \
			Exit(1); \
		} \
	} while(false)

namespace {

constexpr int TestEcPerBlock[40][4] = {
	{ 7, 10, 13, 17}, {10, 16, 22, 28}, {15, 26, 18, 22}, {20, 18, 26, 16},
	{26, 24, 18, 22}, {18, 16, 24, 28}, {20, 18, 18, 26}, {24, 22, 22, 26},
	{30, 22, 20, 24}, {18, 26, 24, 28}, {20, 30, 28, 24}, {24, 22, 26, 28},
	{26, 22, 24, 22}, {30, 24, 20, 24}, {22, 24, 30, 24}, {24, 28, 24, 30},
	{28, 28, 28, 28}, {30, 26, 28, 28}, {28, 26, 26, 26}, {28, 26, 30, 28},
	{28, 26, 28, 30}, {28, 28, 30, 24}, {30, 28, 30, 30}, {30, 28, 30, 30},
	{26, 28, 30, 30}, {28, 28, 28, 30}, {30, 28, 30, 30}, {30, 28, 30, 30},
	{30, 28, 30, 30}, {30, 28, 30, 30}, {30, 28, 30, 30}, {30, 28, 30, 30},
	{30, 28, 30, 30}, {30, 28, 30, 30}, {30, 28, 30, 30}, {30, 28, 30, 30},
	{30, 28, 30, 30}, {30, 28, 30, 30}, {30, 28, 30, 30}, {30, 28, 30, 30}
};

constexpr int TestNumBlocks[40][4] = {
	{ 1,  1,  1,  1}, { 1,  1,  1,  1}, { 1,  1,  2,  2}, { 1,  2,  2,  4},
	{ 1,  2,  4,  4}, { 2,  4,  4,  4}, { 2,  4,  6,  5}, { 2,  4,  6,  6},
	{ 2,  5,  8,  8}, { 4,  5,  8,  8}, { 4,  5,  8, 11}, { 4,  8, 10, 11},
	{ 4,  9, 12, 16}, { 4,  9, 16, 16}, { 6, 10, 12, 18}, { 6, 10, 17, 16},
	{ 6, 11, 16, 19}, { 6, 13, 18, 21}, { 7, 14, 21, 25}, { 8, 16, 20, 25},
	{ 8, 17, 23, 25}, { 9, 17, 23, 34}, { 9, 18, 25, 30}, {10, 20, 27, 32},
	{12, 21, 29, 35}, {12, 23, 34, 37}, {12, 25, 34, 40}, {13, 26, 35, 42},
	{14, 28, 38, 45}, {15, 29, 40, 48}, {16, 31, 43, 51}, {17, 33, 45, 54},
	{18, 35, 48, 57}, {19, 37, 51, 60}, {19, 38, 53, 63}, {20, 40, 56, 66},
	{21, 43, 59, 70}, {22, 45, 62, 74}, {24, 47, 65, 77}, {25, 49, 68, 81}
};

byte TestGfMul(byte a, byte b)
{
	if(a == 0 || b == 0)
		return 0;
	int res = 0;
	for(int i = 0; i < 8; i++) {
		if(b & 1)
			res ^= a;
		bool hi = (a & 0x80) != 0;
		a <<= 1;
		if(hi)
			a ^= 0x1D;
		b >>= 1;
	}
	return (byte)res;
}

bool VerifyRsBlock(const Vector<byte>& data, const Vector<byte>& ec)
{
	int deg = ec.GetCount();
	Vector<byte> gen;
	gen.Add(1);
	byte root = 1;
	for(int i = 0; i < deg; i++) {
		Vector<byte> next(gen.GetCount() + 1, 0);
		for(int j = 0; j < gen.GetCount(); j++) {
			next[j] ^= gen[j];
			next[j + 1] ^= TestGfMul(gen[j], root);
		}
		gen = pick(next);
		root = TestGfMul(root, 2);
	}

	Vector<byte> rem(deg, 0);
	auto feed = [&](byte b) {
		byte factor = b ^ rem[0];
		for(int j = 0; j < deg - 1; j++)
			rem[j] = rem[j + 1];
		rem[deg - 1] = 0;
		if(factor) {
			for(int j = 0; j < deg; j++)
				rem[j] ^= TestGfMul(gen[j + 1], factor);
		}
	};
	for(byte b : data)
		feed(b);
	for(byte b : ec)
		feed(b);
	for(byte b : rem) {
		if(b != 0)
			return false;
	}
	return true;
}

String IndependentDecodeAndVerify(const QrCode& qr, QrCode::EccLevel expected_ecc)
{
	CHECKQR(qr.IsValid());
	int ver = qr.GetVersion();
	int sz = qr.GetSize();
	CHECKQR(sz == 17 + 4 * ver);

	// 1. Verify dark module
	CHECKQR(qr.GetModule(8, sz - 8) == true);

	// 2. Verify all 3 finder patterns
	auto check_finder = [&](int cx, int cy) {
		for(int dy = -3; dy <= 3; dy++) {
			for(int dx = -3; dx <= 3; dx++) {
				int d = max(abs(dx), abs(dy));
				CHECKQR(qr.GetModule(cx + dx, cy + dy) == (d != 2));
			}
		}
	};
	check_finder(3, 3);
	check_finder(sz - 4, 3);
	check_finder(3, sz - 4);

	// 3. Read both copies of format info and verify BCH(15, 5)
	int fmt1 = 0;
	for(int i = 0; i <= 5; i++)
		fmt1 |= (qr.GetModule(8, i) ? 1 : 0) << i;
	fmt1 |= (qr.GetModule(8, 7) ? 1 : 0) << 6;
	fmt1 |= (qr.GetModule(8, 8) ? 1 : 0) << 7;
	fmt1 |= (qr.GetModule(7, 8) ? 1 : 0) << 8;
	for(int i = 9; i < 15; i++)
		fmt1 |= (qr.GetModule(14 - i, 8) ? 1 : 0) << i;

	int fmt2 = 0;
	for(int i = 0; i < 8; i++)
		fmt2 |= (qr.GetModule(sz - 1 - i, 8) ? 1 : 0) << i;
	for(int i = 8; i < 15; i++)
		fmt2 |= (qr.GetModule(8, sz - 15 + i) ? 1 : 0) << i;

	CHECKQR(fmt1 == fmt2);
	int rawfmt = fmt1 ^ 0x5412;
	int data5 = rawfmt >> 10;
	int rem = data5;
	for(int i = 0; i < 10; i++)
		rem = (rem << 1) ^ ((rem >> 9) * 0x537);
	CHECKQR(((data5 << 10) | rem) == rawfmt);

	static constexpr int EccDecode[4] = { 1, 0, 3, 2 };
	int ecc = EccDecode[(data5 >> 3) & 3];
	int mask = data5 & 7;
	CHECKQR(ecc == expected_ecc);

	// 4. Mark function zones and extract unmasked data bits
	Bits isfunc;
	isfunc.Reserve(sz * sz);
	auto mark = [&](int x, int y) {
		if(x >= 0 && y >= 0 && x < sz && y < sz)
			isfunc.Set(y * sz + x, true);
	};
	for(int i = 0; i < sz; i++) {
		mark(6, i);
		mark(i, 6);
	}
	for(int dy = -4; dy <= 4; dy++) {
		for(int dx = -4; dx <= 4; dx++) {
			mark(3 + dx, 3 + dy);
			mark(sz - 4 + dx, 3 + dy);
			mark(3 + dx, sz - 4 + dy);
		}
	}
	if(ver >= 2) {
		int k = ver / 7 + 2;
		int step = (ver == 32) ? 26 : (((sz - 13) / (k - 1) + 1) & ~1);
		Vector<int> ap(k);
		ap[0] = 6;
		ap[k - 1] = sz - 7;
		for(int i = k - 2; i >= 1; i--)
			ap[i] = ap[i + 1] - step;
		for(int i = 0; i < k; i++) {
			for(int j = 0; j < k; j++) {
				if((i == 0 && j == 0) || (i == 0 && j == k - 1) || (i == k - 1 && j == 0))
					continue;
				for(int dy = -2; dy <= 2; dy++)
					for(int dx = -2; dx <= 2; dx++)
						mark(ap[i] + dx, ap[j] + dy);
			}
		}
	}
	for(int i = 0; i <= 8; i++) {
		mark(8, i);
		mark(i, 8);
	}
	for(int i = 0; i < 8; i++) {
		mark(sz - 1 - i, 8);
		mark(8, sz - 1 - i);
	}
	if(ver >= 7) {
		for(int i = 0; i < 18; i++) {
			int a = sz - 11 + (i % 3);
			int b = i / 3;
			mark(a, b);
			mark(b, a);
		}
	}

	Vector<int> bits;
	for(int right = sz - 1; right >= 1; right -= 2) {
		if(right == 6)
			right = 5;
		for(int vert = 0; vert < sz; vert++) {
			for(int j = 0; j < 2; j++) {
				int x = right - j;
				bool upward = (((right + 1) & 2) == 0);
				int y = upward ? (sz - 1 - vert) : vert;
				if(!isfunc.Get(y * sz + x)) {
					bool inv = false;
					switch(mask) {
					case 0: inv = ((x + y) % 2) == 0; break;
					case 1: inv = (y % 2) == 0; break;
					case 2: inv = (x % 3) == 0; break;
					case 3: inv = ((x + y) % 3) == 0; break;
					case 4: inv = ((x / 3 + y / 2) % 2) == 0; break;
					case 5: inv = ((x * y) % 2 + (x * y) % 3) == 0; break;
					case 6: inv = (((x * y) % 2 + (x * y) % 3) % 2) == 0; break;
					case 7: inv = (((x + y) % 2 + (x * y) % 3) % 2) == 0; break;
					}
					bits.Add((qr.GetModule(x, y) ^ inv) ? 1 : 0);
				}
			}
		}
	}

	int totalcw = bits.GetCount() / 8;
	Vector<byte> cw(totalcw);
	for(int i = 0; i < totalcw; i++) {
		byte b = 0;
		for(int j = 0; j < 8; j++)
			b = (b << 1) | bits[i * 8 + j];
		cw[i] = b;
	}

	// 5. De-interleave blocks and verify Reed-Solomon syndromes == 0
	int ecperblk = TestEcPerBlock[ver - 1][ecc];
	int numblks = TestNumBlocks[ver - 1][ecc];
	int numshort = numblks - (totalcw % numblks);
	int shortlen = totalcw / numblks;
	int shortdata = shortlen - ecperblk;

	Vector<Vector<byte>> dblocks(numblks);
	Vector<Vector<byte>> eblocks(numblks);
	for(int b = 0; b < numblks; b++) {
		dblocks[b].SetCount(shortdata + (b < numshort ? 0 : 1));
		eblocks[b].SetCount(ecperblk);
	}

	int pos = 0;
	int maxd = shortdata + (numshort < numblks ? 1 : 0);
	for(int i = 0; i < maxd; i++) {
		for(int b = 0; b < numblks; b++) {
			if(i < dblocks[b].GetCount())
				dblocks[b][i] = cw[pos++];
		}
	}
	for(int i = 0; i < ecperblk; i++) {
		for(int b = 0; b < numblks; b++)
			eblocks[b][i] = cw[pos++];
	}
	CHECKQR(pos == totalcw);

	Vector<int> dbits;
	for(int b = 0; b < numblks; b++) {
		CHECKQR(VerifyRsBlock(dblocks[b], eblocks[b]));
		for(byte byteval : dblocks[b]) {
			for(int j = 7; j >= 0; j--)
				dbits.Add((byteval >> j) & 1);
		}
	}

	// 6. Decode byte-mode header + payload
	int cursor = 0;
	auto read_bits = [&](int n) {
		int v = 0;
		for(int i = 0; i < n; i++)
			v = (v << 1) | dbits[cursor++];
		return v;
	};

	CHECKQR(read_bits(4) == 0x4);
	int count = read_bits(ver <= 9 ? 8 : 16);
	String decoded;
	for(int i = 0; i < count; i++)
		decoded.Cat((char)read_bits(8));
	return decoded;
}

}

CONSOLE_APP_MAIN
{
	StdLogSetup(LOG_COUT | LOG_FILE);
	LOG("Running QrCode autotest...");

	// 1. Default state & invalid inputs
	{
		QrCode qr;
		CHECKQR(!qr.IsValid());
		CHECKQR(!qr);
		CHECKQR(qr.GetVersion() == 0);
		CHECKQR(qr.GetSize() == 0);
		CHECKQR(qr.GetModule(0, 0) == false);
		CHECKQR(qr.GetModule(-5, -5) == false);
		CHECKQR(qr.ToSvg().IsEmpty());

		CHECKQR(QrCode::GetMaxCapacity(QrCode::ECC_L) == 2953);
		CHECKQR(QrCode::GetMaxCapacity(QrCode::ECC_H) == 1273);
		CHECKQR(QrCode::GetMaxCapacity((QrCode::EccLevel)-1) == 0);
		CHECKQR(QrCode::GetMaxCapacity((QrCode::EccLevel)99) == 0);

		CHECKQR(!qr.Encode("test", (QrCode::EccLevel)-1));
		CHECKQR(!qr.Encode("test", (QrCode::EccLevel)4));
		CHECKQR(!qr.IsValid());

		String toobig('A', 2954);
		CHECKQR(!qr.Encode(toobig, QrCode::ECC_L));
		CHECKQR(!qr.IsValid());
	}

	// 2. Round-trip verification across ECC levels, UTF-8, NUL bytes, and Versions 1..40
	{
		Vector<String> payloads;
		payloads.Add("");
		payloads.Add("https://www.ultimatepp.org");
		payloads.Add("Türkçe karakter testi: ğüşıöç ĞÜŞİÖÇ € ₺");
		String bin("A\0B\xFF\x01Z", 6);
		payloads.Add(bin);
		payloads.Add(String('X', 230));  // Version 9-L boundary (8-bit length)
		payloads.Add(String('Y', 231));  // Version 10-L boundary (16-bit length)
		payloads.Add(String('Z', 1273)); // Max ECC_H (Version 40-H)
		payloads.Add(String('M', 2953)); // Max ECC_L (Version 40-L)

		for(const String& p : payloads) {
			for(int e = QrCode::ECC_L; e <= QrCode::ECC_H; e++) {
				auto ecc = (QrCode::EccLevel)e;
				if(p.GetCount() > QrCode::GetMaxCapacity(ecc))
					continue;
				QrCode qr;
				CHECKQR(qr.Encode(p, ecc));
				CHECKQR(qr.IsValid());
				String out = IndependentDecodeAndVerify(qr, ecc);
				CHECKQR(out == p);
			}
		}

		// Explicitly cover Version 32 special alignment step (26)
		QrCode qr32;
		CHECKQR(qr32.Encode(String('Q', 1900), QrCode::ECC_L));
		CHECKQR(qr32.GetVersion() == 32);
		CHECKQR(IndependentDecodeAndVerify(qr32, QrCode::ECC_L) == String('Q', 1900));
	}

	// 3. Copy / Move & Bounds safety
	{
		QrCode a;
		CHECKQR(a.Encode("Clone & Move Test", QrCode::ECC_Q));
		int sz = a.GetSize();
		CHECKQR(a.GetModule(-1, 0) == false);
		CHECKQR(a.GetModule(0, -1) == false);
		CHECKQR(a.GetModule(sz, 0) == false);
		CHECKQR(a.GetModule(0, sz) == false);

		QrCode b = clone(a);
		CHECKQR(b.IsValid());
		CHECKQR(b.GetSize() == sz);
		for(int y = 0; y < sz; y++)
			for(int x = 0; x < sz; x++)
				CHECKQR(a(x, y) == b(x, y));

		QrCode c = pick(b);
		CHECKQR(c.IsValid());
		CHECKQR(IndependentDecodeAndVerify(c, QrCode::ECC_Q) == "Clone & Move Test");
	}

	// 4. Defensive SVG generation & U++ Color handling
	{
		QrCode qr;
		CHECKQR(qr.Encode("https://www.ultimatepp.org", QrCode::ECC_M));

		QrCode::Style st;
		st.quietzone = -10;               // Clamped to 0
		st.modulesize = -5;               // Clamped to 1
		st.ink = Null;                     // Falls back to #000000
		st.paper = Color(240, 244, 248);
		st.shape = (QrCode::Shape) 99; // Falls back to SQUARE

		String svg = qr.ToSvg(st);
		CHECKQR(!svg.IsEmpty());
		CHECKQR(svg.Find("<svg ") >= 0);
		CHECKQR(svg.Find("fill=\"#000000\"") >= 0);
		CHECKQR(svg.Find("fill=\"#F0F4F8\"") >= 0);
		CHECKQR(svg.EndsWith("</svg>\n"));

		// Null paper implies transparent background
		st.ink = Color(22, 56, 118);
		st.paper = Null;
		st.quietzone = 4;
		st.modulesize = 8;
		st.shape = QrCode::Shape::Round;
		String rsvg = qr.ToSvg(st);
		CHECKQR(rsvg.Find("fill=\"#163876\"") >= 0);
		CHECKQR(rsvg.Find("<rect width=") < 0);

		st.transparent = true;
		st.shape = QrCode::Shape::Dots;
		CHECKQR(!qr.ToSvg(st).IsEmpty());
	}

	LOG("All QrCode autotests PASSED.");
}