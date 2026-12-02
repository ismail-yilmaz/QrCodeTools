topic "QrDraw";
[i448;a25;kKO9;2 $$1,0#37138531426314131252341829483380:class]
[l288;2 $$2,2#27521748481378242620020725143825:desc]
[0 $$3,0#96390100711032703541132217272105:end]
[H6;0 $$4,0#05600065144404261032431302351956:begin]
[i448;a25;kKO9;2 $$5,0#37138531426314131252341829483370:item]
[l288;a4;*@5;1 $$6,6#70004532496200323422659154056402:requirement]
[l288;i1121;b17;O9;~~~.1408;2 $$7,0#10431211400427159095818037425705:param]
[i448;b42;O9;2 $$8,8#61672508125594000341940100500538:tparam]
[b42;2 $$9,9#13035079074754324216151401829390:normal]
[2 $$0,0#00000000000000000000000000000000:Default]
[{_} 
[ {{10000@(113.42.0) [s0;%% [*@7;4 QrDraw]]}}&]
[s0; &]
[s2; This package extends [C^topic`:`/`/QrCode`/src`/Upp`_QrCode`_en`-us`#Upp`:`:QrCode^ Q
rCode] with anti`-aliased raster rendering via Painter, direct 
painting onto any U`+`+ Draw surface, Image generation with optional 
alpha transparency, and PNG encoding.&]
[s0; &]
[ {{10000F(128)G(128)@1 [s0;%% [* Function List]]}}&]
[s3; &]
[s5;:Upp`:`:PaintQrCode`(Draw`&`,const Rect`&`,const QrCode`&`,const Style`&`): [@(0.0.255) v
oid] [* PaintQrCode](Draw[@(0.0.255) `&] [*@3 w], [@(0.0.255) const] 
Rect[@(0.0.255) `&] [*@3 r], [@(0.0.255) const] QrCode[@(0.0.255) `&] 
[*@3 qr], [@(0.0.255) const] Style[@(0.0.255) `&] [*@3 style] [@(0.0.255) `=] 
Style())&]
[s5;:Upp`:`:PaintQrCode`(Draw`&`,int`,int`,int`,int`,const QrCode`&`,const Style`&`): [@(0.0.255) v
oid] [* PaintQrCode](Draw[@(0.0.255) `&] [*@3 w], [@(0.0.255) int] [*@3 x], 
[@(0.0.255) int] [*@3 y], [@(0.0.255) int] [*@3 cx], [@(0.0.255) int] [*@3 cy], 
[@(0.0.255) const] QrCode[@(0.0.255) `&] [*@3 qr], [@(0.0.255) const] 
Style[@(0.0.255) `&] [*@3 style] [@(0.0.255) `=] Style())&]
[s2;%% Renders [%-*@3 qr] centered inside rectangle [%-*@3 r] (or [%-*@3 x], 
[%-*@3 y], [%-*@3 cx], [%-*@3 cy]) on target Draw context [%-*@3 w] using 
[%-*@3 style]. The QR symbol scales uniformly to fit the smaller 
dimension of the rectangular area. Does nothing if qr is invalid 
or [%-*@3 r] (or [%-*@3 x], [%-*@3 y], [%-*@3 cx], [%-*@3 cy]) is empty.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:QrCodeToImage`(const QrCode`&`,Size`,const Style`&`): Image 
[* QrCodeToImage]([@(0.0.255) const] QrCode[@(0.0.255) `&] [*@3 qr], 
Size [*@3 sz], [@(0.0.255) const] Style[@(0.0.255) `&] [*@3 style] [@(0.0.255) `=] 
Style())&]
[s5;:Upp`:`:QrCodeToImage`(const QrCode`&`,int`,const Style`&`): Image 
[* QrCodeToImage]([@(0.0.255) const] QrCode[@(0.0.255) `&] [*@3 qr], 
[@(0.0.255) int] [*@3 pxsize] [@(0.0.255) `=] [@3 512], [@(0.0.255) const] 
Style[@(0.0.255) `&] [*@3 style] [@(0.0.255) `=] Style())&]
[s2;%% Renders [%-*@3 qr] into an anti`-aliased [^topic`:`/`/Draw`/src`/Image`_en`-us^ Im
age] of dimensions [%-*@3 sz ](clamped to [C@5 1..16384]) or a square 
Size([%-*@3 pxsize][%-  ], [%-*@3 pxsize]). When style.transparent 
is true or [%-*@3 style].paper color is Null, the returned [^topic`:`/`/Draw`/src`/Image`_en`-us^ I
mage] preserves a transparent alpha channel. Returns Null if 
qr is invalid or the requested size is non`-positive.&]
[s3;%% &]
[s4; &]
[s5;:Upp`:`:QrCodeToPng`(Stream`&`,const QrCode`&`,int`,const Style`&`): [@(0.0.255) bo
ol] [* QrCodeToPng](Stream[@(0.0.255) `&] [*@3 out], [@(0.0.255) const] 
QrCode[@(0.0.255) `&] [*@3 qr], [@(0.0.255) int] [*@3 pxsize] [@(0.0.255) `=] 
[@3 512], [@(0.0.255) const] Style[@(0.0.255) `&] [*@3 style] [@(0.0.255) `=] 
Style())&]
[s5;:Upp`:`:QrCodeToPng`(const QrCode`&`,int`,const Style`&`): String 
[* QrCodeToPng]([@(0.0.255) const] QrCode[@(0.0.255) `&] [*@3 qr], [@(0.0.255) int] 
[*@3 pxsize] [@(0.0.255) `=] [@3 512], [@(0.0.255) const] Style[@(0.0.255) `&] 
[*@3 style] [@(0.0.255) `=] Style())&]
[s2;%% Encodes [%-*@3 qr] as a square PNG image of side [%-*@3 pxsize] 
(clamped to [C@5 1..16384]), either writing directly to output 
stream [%-*@3 out] (returning true on success, or false on invalid 
input or stream error) or returning the encoded PNG bytes as 
a String (or a void String on failure).&]
[s0;%% ]]