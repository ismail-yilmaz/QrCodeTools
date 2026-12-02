#include "QrCode.h"

namespace Upp {

namespace {

constexpr int QR_MAX_VERSION      = 40;
constexpr int QR_MAX_EC_CODEWORDS = 30;
constexpr int QR_MAX_BLOCKS       = 81;

constexpr int DataCapacity[4][QR_MAX_VERSION] = {
	// ECC_L
	{
		  17,   32,   53,   78,  106,  134,  154,  192,  230,  271,
		 321,  367,  425,  458,  520,  586,  644,  718,  792,  858,
		 929, 1003, 1091, 1171, 1273, 1367, 1465, 1528, 1628, 1732,
		1840, 1952, 2068, 2188, 2303, 2431, 2563, 2699, 2809, 2953
	},
	// ECC_M
	{
		  14,   26,   42,   62,   84,  106,  122,  152,  180,  213,
		 251,  287,  331,  362,  412,  450,  504,  560,  624,  666,
		 711,  779,  857,  911,  997, 1059, 1125, 1190, 1264, 1370,
		1452, 1538, 1628, 1722, 1809, 1911, 1989, 2099, 2213, 2331
	},
	// ECC_Q
	{
		  11,   20,   32,   46,   60,   74,   86,  108,  130,  151,
		 177,  203,  241,  258,  292,  322,  364,  394,  442,  482,
		 509,  565,  611,  661,  715,  751,  805,  868,  908,  982,
		1030, 1112, 1168, 1228, 1283, 1351, 1423, 1499, 1579, 1663
	},
	// ECC_H
	{
		   7,   14,   24,   34,   44,   58,   64,   84,   98,  119,
		 137,  155,  177,  194,  220,  250,  280,  310,  338,  382,
		 403,  439,  461,  511,  535,  593,  625,  658,  698,  742,
		 790,  842,  898,  958,  983, 1051, 1093, 1139, 1219, 1273
	}
};

constexpr int EcCodewordsPerBlock[QR_MAX_VERSION][4] = {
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

constexpr int NumEcBlocks[QR_MAX_VERSION][4] = {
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

void CopyBits(Bits& dst, const Bits& src, int nbits)
{
	dst.Clear();
	if(nbits <= 0)
		return;
	dst.Reserve(nbits);
	for(int i = 0; i < nbits; i++) {
		if(src.Get(i))
			dst.Set(i, true);
	}
}

int GetTotalCodewords(int ver)
{
	int sz = 17 + 4 * ver;
	int k = ver / 7 + 2;
	int mod = sz * sz - 192 - 2 * (sz - 16) - 31;
	if(ver >= 7)
		mod -= 36;
	if(ver >= 2)
		mod -= 25 * (k * k - 3) - 10 * (k - 2);
	return mod / 8;
}

byte GfMul(byte a, byte b)
{
	static byte exp[512];
	static byte log[256];
	ONCELOCK {
		int v = 1;
		for(int i = 0; i < 255; i++) {
			exp[i] = (byte)v;
			exp[i + 255] = (byte)v;
			log[v] = (byte)i;
			v <<= 1;
			if(v & 0x100)
				v ^= 0x11D;
		}
	}
	return (!a || !b) ? 0 : exp[log[a] + log[b]];
}

void BuildRsGenerator(int deg, byte* poly)
{
	memset(poly, 0, deg + 1);
	poly[0] = 1;
	byte root = 1;
	for(int i = 0; i < deg; i++) {
		for(int j = i; j >= 0; j--)
			poly[j + 1] ^= GfMul(poly[j], root);
		root = GfMul(root, 2);
	}
}

void ComputeRsRemainder(const byte* data, int len, const byte* gen, int deg, byte* rem)
{
	memset(rem, 0, deg);
	for(int i = 0; i < len; i++) {
		byte factor = data[i] ^ rem[0];
		if(deg > 1)
			memmove(rem, rem + 1, deg - 1);
		rem[deg - 1] = 0;
		if(factor != 0) {
			for(int j = 0; j < deg; j++)
				rem[j] ^= GfMul(gen[j + 1], factor);
		}
	}
}

class BitPacker {
public:
	StringStream out;
	dword        acc;
	int          bits;

	explicit BitPacker(int reserve)
	: acc(0)
	, bits(0)
	{
		out.Reserve(reserve);
	}

	int GetBitCount() const
	{
		return (int) out.GetSize() * 8 + bits;
	}
	
	int GetByteCount() const
	{
		return (int) out.GetSize();
	}

	void PutBits(dword val, int count)
	{
		acc = (acc << count) | (val & ((1u << count) - 1u));
		bits += count;
		while(bits >= 8) {
			bits -= 8;
			out.Put((acc >> bits) & 0xFF);
		}
	}

	void PutBytes(const char* data, int len)
	{
		if(bits == 0) {
			out.Put(data, len);
			return;
		}
		for(int i = 0; i < len; i++) {
			acc = (acc << 8) | (byte)data[i];
			out.Put((acc >> bits) & 0xFF);
		}
	}

	void AlignToByte()
	{
		if(bits > 0) {
			out.Put((acc << (8 - bits)) & 0xFF);
			acc = 0;
			bits = 0;
		}
	}
};

Buffer<byte> BuildCodewords(const String& rawdata, int totalcw, int ecperblk, int numblks)
{
	byte gen[QR_MAX_EC_CODEWORDS + 1];
	BuildRsGenerator(ecperblk, gen);

	int numshort = numblks - (totalcw % numblks);
	int shortlen = totalcw / numblks;
	int shortdata = shortlen - ecperblk;

	int blockoff[QR_MAX_BLOCKS];
	int blocklen[QR_MAX_BLOCKS];
	Buffer<byte> ec(numblks * ecperblk, 0);

	const byte* src = (const byte*)~rawdata;
	int off = 0;
	for(int b = 0; b < numblks; b++) {
		int dlen = shortdata + (b < numshort ? 0 : 1);
		blockoff[b] = off;
		blocklen[b] = dlen;
		ComputeRsRemainder(src + off, dlen, gen, ecperblk, &ec[b * ecperblk]);
		off += dlen;
	}

	Buffer<byte> cw(totalcw);
	int pos = 0;
	int maxd = shortdata + (numshort < numblks ? 1 : 0);
	for(int i = 0; i < maxd; i++) {
		for(int b = 0; b < numblks; b++) {
			if(i < blocklen[b])
				cw[pos++] = src[blockoff[b] + i];
		}
	}
	for(int i = 0; i < ecperblk; i++) {
		for(int b = 0; b < numblks; b++)
			cw[pos++] = ec[b * ecperblk + i];
	}
	return cw;
}

class MatrixBuilder {
public:
	int  version;
	int  size;
	Bits grid;
	Bits isfunc;

	MatrixBuilder(int ver)
	: version(ver)
	, size(17 + 4 * ver)
	{
		grid.Reserve(size * size);
		isfunc.Reserve(size * size);
	}

	void SetFunc(int x, int y, bool dark)
	{
		if(x >= 0 && y >= 0 && x < size && y < size) {
			int idx = y * size + x;
			grid.Set(idx, dark);
			isfunc.Set(idx, true);
		}
	}

	void DrawFinder(int cx, int cy)
	{
		for(int dy = -4; dy <= 4; dy++) {
			for(int dx = -4; dx <= 4; dx++) {
				int d = max(abs(dx), abs(dy));
				SetFunc(cx + dx, cy + dy, d != 2 && d != 4);
			}
		}
	}

	void DrawAlignment(int cx, int cy)
	{
		for(int dy = -2; dy <= 2; dy++) {
			for(int dx = -2; dx <= 2; dx++) {
				int d = max(abs(dx), abs(dy));
				SetFunc(cx + dx, cy + dy, d != 1);
			}
		}
	}

	void DrawFunctionPatterns()
	{
		for(int i = 0; i < size; i++) {
			SetFunc(6, i, (i & 1) == 0);
			SetFunc(i, 6, (i & 1) == 0);
		}

		DrawFinder(3, 3);
		DrawFinder(size - 4, 3);
		DrawFinder(3, size - 4);

		if(version >= 2) {
			int k = version / 7 + 2;
			int step = (version == 32) ? 26 : (((size - 13) / (k - 1) + 1) & ~1);
			int ap[7];
			ap[0] = 6;
			ap[k - 1] = size - 7;
			
			for(int i = k - 2; i >= 1; i--)
				ap[i] = ap[i + 1] - step;

			for(int i = 0; i < k; i++) {
				for(int j = 0; j < k; j++) {
					if((i == 0 && j == 0) || (i == 0 && j == k - 1) || (i == k - 1 && j == 0))
						continue;
					DrawAlignment(ap[i], ap[j]);
				}
			}
		}

		for(int i = 0; i <= 8; i++) {
			if(i != 6) {
				SetFunc(8, i, false);
				SetFunc(i, 8, false);
			}
		}
		
		for(int i = 0; i < 8; i++) {
			SetFunc(size - 1 - i, 8, false);
			SetFunc(8, size - 1 - i, false);
		}
		
		SetFunc(8, size - 8, true);

		if(version >= 7) {
			int rem = version;
			for(int i = 0; i < 12; i++)
				rem = (rem << 1) ^ ((rem >> 11) * 0x1F25);
			int bits = (version << 12) | rem;
			for(int i = 0; i < 18; i++) {
				bool bit = ((bits >> i) & 1) != 0;
				int a = size - 11 + (i % 3);
				int b = i / 3;
				SetFunc(a, b, bit);
				SetFunc(b, a, bit);
			}
		}
	}

	void DrawCodewords(const byte* cw, int totalcw)
	{
		int bitidx = 0;
		int totalbits = totalcw * 8;
		for(int right = size - 1; right >= 1; right -= 2) {
			if(right == 6)
				right = 5;
			for(int vert = 0; vert < size; vert++) {
				for(int j = 0; j < 2; j++) {
					int x = right - j;
					bool upward = (((right + 1) & 2) == 0);
					int y = upward ? (size - 1 - vert) : vert;
					int idx = y * size + x;
					if(!isfunc.Get(idx) && bitidx < totalbits) {
						bool bit = ((cw[bitidx >> 3] >> (7 - (bitidx & 7))) & 1) != 0;
						grid.Set(idx, bit);
						bitidx++;
					}
				}
			}
		}
	}

	void ApplyMask(Bits& target, int mask) const
	{
		for(int y = 0; y < size; y++) {
			for(int x = 0; x < size; x++) {
				int idx = y * size + x;
				if(isfunc.Get(idx))
					continue;
				bool inv = false;
				switch(mask) {
				case 0:
					inv = ((x + y) % 2) == 0;
					break;
				case 1:
					inv = (y % 2) == 0;
					break;
				case 2:
					inv = (x % 3) == 0;
					break;
				case 3:
					inv = ((x + y) % 3) == 0;
					break;
				case 4:
					inv = ((x / 3 + y / 2) % 2) == 0;
					break;
				case 5:
					inv = ((x * y) % 2 + (x * y) % 3) == 0;
					break;
				case 6:
					inv = (((x * y) % 2 + (x * y) % 3) % 2) == 0;
					break;
				case 7:
					inv = (((x + y) % 2 + (x * y) % 3) % 2) == 0;
					break;
				}
				if(inv)
					target.Set(idx, !target.Get(idx));
			}
		}
	}

	void DrawFormatBits(Bits& target, int ecc, int mask) const
	{
		static constexpr int EccBits[4] = {1, 0, 3, 2};

		int data = (EccBits[ecc] << 3) | mask;
		int rem = data;

		for(int i = 0; i < 10; i++)
			rem = (rem << 1) ^ ((rem >> 9) * 0x537);

		int bits = ((data << 10) | rem) ^ 0x5412;

		for(int i = 0; i <= 5; i++)
			target.Set(i * size + 8, ((bits >> i) & 1) != 0);

		target.Set(7 * size + 8, ((bits >> 6) & 1) != 0);
		target.Set(8 * size + 8, ((bits >> 7) & 1) != 0);
		target.Set(8 * size + 7, ((bits >> 8) & 1) != 0);

		for(int i = 9; i < 15; i++)
			target.Set(8 * size + (14 - i), ((bits >> i) & 1) != 0);

		for(int i = 0; i < 8; i++)
			target.Set(8 * size + (size - 1 - i), ((bits >> i) & 1) != 0);

		for(int i = 8; i < 15; i++)
			target.Set((size - 15 + i) * size + 8, ((bits >> i) & 1) != 0);

		target.Set((size - 8) * size + 8, true);
	}

	int ComputePenalty(const Bits& b) const
	{
		int pen = 0;
		int dark = 0;

		// N1 + N3 horizontal scan + N4 dark module popcount
		for(int y = 0; y < size; y++) {
			int row = y * size;
			bool prev = b.Get(row);
			if(prev)
				dark++;
			int run = 1;
			dword win = prev ? 1u : 0u;
			for(int x = 1; x < size; x++) {
				bool cur = b.Get(row + x);
				if(cur)
					dark++;
				if(cur == prev) {
					run++;
					if(run == 5)
						pen += 3;
					else if(run > 5)
						pen += 1;
				}
				else {
					prev = cur;
					run = 1;
				}
				win = ((win << 1) | (cur ? 1u : 0u)) & 0x7FFu;
				if(x >= 10 && (win == 0x5D0u || win == 0x05Du))
					pen += 40;
			}
		}

		// N1 + N3 vertical scan
		for(int x = 0; x < size; x++) {
			bool prev = b.Get(x);
			int run = 1;
			dword win = prev ? 1u : 0u;
			for(int y = 1; y < size; y++) {
				bool cur = b.Get(y * size + x);
				if(cur == prev) {
					run++;
					if(run == 5)
						pen += 3;
					else if(run > 5)
						pen += 1;
				}
				else {
					prev = cur;
					run = 1;
				}
				win = ((win << 1) | (cur ? 1u : 0u)) & 0x7FFu;
				if(y >= 10 && (win == 0x5D0u || win == 0x05Du))
					pen += 40;
			}
		}

		// N2: 2x2 same-color blocks
		for(int y = 0; y < size - 1; y++) {
			int r0 = y * size;
			int r1 = r0 + size;
			for(int x = 0; x < size - 1; x++) {
				bool c = b.Get(r0 + x);
				if(c == b.Get(r0 + x + 1) && c == b.Get(r1 + x) && c == b.Get(r1 + x + 1))
					pen += 3;
			}
		}

		// N4: Dark module balance
		int pct = (dark * 100) / (size * size);
		pen += (abs(pct - 50) / 5) * 10;
		return pen;
	}
};

bool IsFinderModule(int x, int y, int sz)
{
	return (x < 7 && y < 7) || (x >= sz - 7 && y < 7) || (x < 7 && y >= sz - 7);
}

void WriteHexColor(Stream& out, Color c, Color fallback)
{
	c = Nvl(c, fallback);
	out << Format("#%02X%02X%02X", c.GetR(), c.GetG(), c.GetB());
}

String SvgHex(Color c)
{
	return Format("#%02x%02x%02x", c.GetR(), c.GetG(), c.GetB());
}

void AppendRoundedRectPath(String& d, double x, double y, double w, double h, double r, bool ccw)
{
	double x0 = x;
	double y0 = y;
	double x1 = x + w;
	double y1 = y + h;
	double k = r * 0.55228475;

	if(!ccw) {
		d << Format("M%.3f %.3f L%.3f %.3f "
		            "C%.3f %.3f %.3f %.3f %.3f %.3f L%.3f %.3f "
		            "C%.3f %.3f %.3f %.3f %.3f %.3f L%.3f %.3f "
		            "C%.3f %.3f %.3f %.3f %.3f %.3f L%.3f %.3f "
		            "C%.3f %.3f %.3f %.3f %.3f %.3f Z ",
		            x0 + r, y0, x1 - r, y0,
		            x1 - r + k, y0, x1, y0 + r - k, x1, y0 + r, x1, y1 - r,
		            x1, y1 - r + k, x1 - r + k, y1, x1 - r, y1, x0 + r, y1,
		            x0 + r - k, y1, x0, y1 - r + k, x0, y1 - r, x0, y0 + r,
		            x0, y0 + r - k, x0 + r - k, y0, x0 + r, y0);
	}
	else {
		d << Format("M%.3f %.3f "
		            "C%.3f %.3f %.3f %.3f %.3f %.3f L%.3f %.3f "
		            "C%.3f %.3f %.3f %.3f %.3f %.3f L%.3f %.3f "
		            "C%.3f %.3f %.3f %.3f %.3f %.3f L%.3f %.3f "
		            "C%.3f %.3f %.3f %.3f %.3f %.3f L%.3f %.3f Z ",
		            x0 + r, y0,
		            x0 + r - k, y0, x0, y0 + r - k, x0, y0 + r, x0, y1 - r,
		            x0, y1 - r + k, x0 + r - k, y1, x0 + r, y1, x1 - r, y1,
		            x1 - r + k, y1, x1, y1 - r + k, x1, y1 - r, x1, y0 + r,
		            x1, y0 + r - k, x1 - r + k, y0, x1 - r, y0, x0 + r, y0);
	}
}

}

QrCode::Style::Style()
: ink(Color(18, 20, 24))
, paper(White())
, transparent(false)
, quietzone(4)
, modulesize(10)
, pixelsize(0)
, shape(Shape::Square)
{
}

QrCode::QrCode()
{
	version = 0;
	size = 0;
}

QrCode::QrCode(const QrCode& s)
: version(s.version)
, size(s.size)
{
	CopyBits(modules, s.modules, size * size);
}

QrCode& QrCode::operator=(const QrCode& s)
{
	if(this != &s) {
		version = s.version;
		size = s.size;
		CopyBits(modules, s.modules, size * size);
	}
	return *this;
}

void QrCode::Clear()
{
	version = 0;
	size = 0;
	modules.Clear();
}

int QrCode::GetMaxCapacity(EccLevel ecc)
{
	if(ecc < ECC_L || ecc > ECC_H)
		return 0;
	return DataCapacity[ecc][QR_MAX_VERSION - 1];
}

bool QrCode::GetModule(int x, int y) const
{
	if(!IsValid() || x < 0 || y < 0 || x >= size || y >= size)
		return false;
	return modules.Get(y * size + x);
}

bool QrCode::Encode(const String& text, EccLevel ecc)
{
	Clear();
	if(ecc < ECC_L || ecc > ECC_H)
		return false;

	int len = text.GetCount();
	int idx = FindLowerBound(SubRange(DataCapacity[ecc], QR_MAX_VERSION), len);
	if(idx >= QR_MAX_VERSION)
		return false;

	int ver = idx + 1;
	int totalcw = GetTotalCodewords(ver);
	int ecperblk = EcCodewordsPerBlock[ver - 1][ecc];
	int numblks = NumEcBlocks[ver - 1][ecc];
	int datacw = totalcw - ecperblk * numblks;
	int databits = datacw * 8;

	BitPacker bp(datacw);
	bp.PutBits(0x4, 4);
	bp.PutBits((dword)len, ver <= 9 ? 8 : 16);
	if(len > 0)
		bp.PutBytes(~text, len);

	int term = min(4, databits - bp.GetBitCount());
	if(term > 0)
		bp.PutBits(0, term);
	bp.AlignToByte();

	for(int pad = 0; bp.GetByteCount() < datacw; pad++)
		bp.out.Put((pad & 1) ? 0x11 : 0xEC);

	String rawdata = bp.out.GetResult();
	ASSERT(rawdata.GetCount() == datacw);

	Buffer<byte> codewords = BuildCodewords(rawdata, totalcw, ecperblk, numblks);

	MatrixBuilder mb(ver);
	mb.DrawFunctionPatterns();
	mb.DrawCodewords(~codewords, totalcw);

	Bits cand;
	int bestmask = 0;
	int bestpen = INT_MAX;
	for(int m = 0; m < 8; m++) {
		CopyBits(cand, mb.grid, mb.size * mb.size);
		mb.ApplyMask(cand, m);
		mb.DrawFormatBits(cand, ecc, m);
		int pen = mb.ComputePenalty(cand);
		if(pen < bestpen) {
			bestpen = pen;
			bestmask = m;
		}
	}

	mb.ApplyMask(mb.grid, bestmask);
	mb.DrawFormatBits(mb.grid, ecc, bestmask);

	version = ver;
	size = mb.size;
	modules = pick(mb.grid);
	return true;
}

bool QrCode::WriteSvg(Stream& out, const Style& style) const
{
	if(!IsValid() || out.IsError())
		return false;

	int sz = GetSize();
	int qz = clamp(style.quietzone, 0, 64);
	int m  = clamp(style.modulesize, 1, 1024);
	int total = sz + qz * 2;
	int px = style.pixelsize > 0 ? clamp(style.pixelsize, 1, 16384) : total * m;

	Color ink = IsNull(style.ink) ? Black() : style.ink;
	bool trans = style.transparent || IsNull(style.paper);
	Color paper = trans ? White() : style.paper;

	Shape shape = style.shape;
	if(shape != Shape::Square && shape != Shape::Round && shape != Shape::Dots)
		shape = Shape::Square;

	String svg;
	svg << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
	    << "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 "
	    << total << ' ' << total << "\" width=\"" << px << "\" height=\"" << px << "\">\n";

	if(!trans)
		svg << "  <rect x=\"0\" y=\"0\" width=\"" << total << "\" height=\"" << total
		    << "\" fill=\"" << SvgHex(paper) << "\"/>\n";

	if(shape == Shape::Square) {
		svg << "  <path fill=\"" << SvgHex(ink) << "\" d=\"";
		for(int y = 0; y < sz; y++) {
			int x = 0;
			while(x < sz) {
				if(!GetModule(x, y)) {
					x++;
					continue;
				}
				int run = 1;
				while(x + run < sz && GetModule(x + run, y))
					run++;
				svg << 'M' << (x + qz) << ' ' << (y + qz)
				    << " h" << run << " v1 h" << -run << " z ";
				x += run;
			}
		}
		svg << "\"/>\n";
	}
	else {
		auto isfinder = [&](int x, int y) {
			return (x < 7 && y < 7) || (x >= sz - 7 && y < 7) || (x < 7 && y >= sz - 7);
		};

		svg << "  <g fill=\"" << SvgHex(ink) << "\">\n";
		svg << "    <path fill-rule=\"evenodd\" d=\"";
		auto addfinder = [&](int fx, int fy) {
			double x = fx + qz;
			double y = fy + qz;
			AppendRoundedRectPath(svg, x, y, 7.0, 7.0, 1.6, false);
			AppendRoundedRectPath(svg, x + 1.0, y + 1.0, 5.0, 5.0, 1.0, true);
			AppendRoundedRectPath(svg, x + 2.0, y + 2.0, 3.0, 3.0, 0.7, false);
		};
		addfinder(0, 0);
		addfinder(sz - 7, 0);
		addfinder(0, sz - 7);
		svg << "\"/>\n";

		for(int y = 0; y < sz; y++) {
			for(int x = 0; x < sz; x++) {
				if(isfinder(x, y) || !GetModule(x, y))
					continue;
				if(shape == Shape::Round)
					svg << Format("    <rect x=\"%.2f\" y=\"%.2f\" width=\"0.88\" height=\"0.88\" rx=\"0.30\" ry=\"0.30\"/>\n",
					              x + qz + 0.06, y + qz + 0.06);
				else
					svg << Format("    <circle cx=\"%.2f\" cy=\"%.2f\" r=\"0.42\"/>\n",
					              x + qz + 0.5, y + qz + 0.5);
			}
		}
		svg << "  </g>\n";
	}

	svg << "</svg>\n";
	out.Put(svg);
	out.Flush();
	return !out.IsError();
}

String QrCode::ToSvg(const Style& style) const
{
	StringStream ss;
	return WriteSvg(ss, style) ? ss.GetResult() : String::GetVoid();
}

}