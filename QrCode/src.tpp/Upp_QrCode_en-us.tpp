topic "QrCode";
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
[ {{10000@(113.42.0) [s0;%% [*@7;4 QrCode]]}}&]
[s0; &]
[s1;:Upp`:`:QrCode: [@(0.0.255)3 class][3  ][*3 QrCode][3  ][@(0.0.255)3 :][3  
Moveable<][*3 QrCode][3 >]&]
[s2;%% This is a `"headless`" ISO/IEC 18004 QR Code encoder and SVG 
generator. It encodes arbitrary binary or UTF`-8 byte payloads 
across all 40 standard symbol versions ([C@5 21×21] to [C@5 177×177] 
modules), computes Reed`-Solomon error correction codewords, 
evaluates all 8 standard mask patterns to minimize visual penalty 
scores, and renders square, rounded, or dot`-styled SVG output.&]
[s3; &]
[ {{10000F(128)G(128)@1 [s0;%% [* Enumerators and Nested Structures]]}}&]
[s3; &]
[s5;:Upp`:`:QrCode`:`:EccLevel: [@(0.0.255)3 enum][3  ][*3 EccLevel]&]
[s2;b17;a17;%% Reed`-Solomon error correction level controlling damage 
recovery capacity versus maximum payload size.&]
[s7;i1120;a17;:Upp`:`:QrCode`:`:ECC`_L:%% [%-*C@3 ECC`_L]-|Level L (`~7% 
codeword recovery capacity).&]
[s7;i1120;a17;:Upp`:`:QrCode`:`:ECC`_M:%% [%-*C@3 ECC`_M]-|Level M (`~15% 
codeword recovery capacity, default) .&]
[s7;i1120;a17;:Upp`:`:QrCode`:`:ECC`_Q:%% [%-*C@3 ECC`_Q]-|Level Q (`~25% 
codeword recovery capacity).&]
[s7;i1120;a17;:Upp`:`:QrCode`:`:ECC`_H:%% [%-*C@3 ECC`_H]-|Level H (`~30% 
codeword recovery capacity).&]
[s3; &]
[s4; &]
[s5;:Upp`:`:QrCode`:`:Shape: [@(0.0.255)3 enum class][3  ][*3 Shape]&]
[s2;%% Visual module geometry used when rendering SVG or raster output.&]
[s7;i1120;a17;:Upp`:`:QrCode`:`:Square:%% [%-*C@3 Square]-|Standard 
square modules merged into horizontal SVG runs (default).&]
[s7;i1120;a17;:Upp`:`:QrCode`:`:Round:%% [%-*C@3 Round]-|Rounded rectangle 
data modules with rounded finder rings.&]
[s7;i1120;a17;:Upp`:`:QrCode`:`:Dots:%% [%-*C@3 Dots]-|Circular dot 
data modules with rounded finder rings. .&]
[s3; &]
[s4; &]
[s1;:Upp`:`:QrCode`:`:Style: [@(0.0.255)3 struct][3  ][*3 Style]&]
[s2;%% Visual styling parameters shared between [C^topic`:`/`/QrCode`/src`/Upp`_QrCode`_en`-us`#Upp`:`:QrCode^ Q
rCode] SVG generation and QrCodeDraw raster rendering:&]
[s3; &]
[s4; &]
[s5;:Upp`:`:QrCode`:`:Style`:`:ink: Color [* ink]&]
[s2;%% Dark module foreground color.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:QrCode`:`:Style`:`:paper: Color [* paper]&]
[s2;%% Dark module background color.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:QrCode`:`:Style`:`:transparent: [@(0.0.255) bool] [* transparent]&]
[s2;%% When true, omits the background fill to produce a transparent 
backdrop. Defaults to false.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:QrCode`:`:Style`:`:quietzone: [@(0.0.255) int] [* quietzone]&]
[s2;%% Margin width around the symbol in modules, clamped to[C@5  0..64]. 
Defaults to [C@5 4].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:QrCode`:`:Style`:`:modulesize: [@(0.0.255) int] [* modulesize]&]
[s2;%% Pixel size per module used to compute SVG width and height 
attributes, clamped to [C@5 1..1024]. Defaults to [C@5 10].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:QrCode`:`:Style`:`:pixelsize: [@(0.0.255) int] [* pixelsize]&]
[s2;%% Target SVG width and height attributes in pixels, clamped 
to [C@5 1..16384]. When greater than [C@5 0], overrides [^topic`:`/`/QrCode`/src`/Upp`_QrCode`_en`-us`#Upp`:`:QrCode`:`:Style`:`:modulesize^ m
odulesize]. Defaults to [C@5 0].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:QrCode`:`:Style`:`:shape: Shape [* shape]&]
[s2;%% Module geometry style. Defaults to [^topic`:`/`/QrCode`/src`/Upp`_QrCode`_en`-us`#Upp`:`:QrCode`:`:Square^ S
hape`::Square].&]
[s3; &]
[ {{10000F(128)G(128)@1 [s0;%% [* Constructor detail]]}}&]
[s3; &]
[s5;:Upp`:`:QrCode`:`:QrCode`(`): [* QrCode]()&]
[s2;%% Default constructor. Constructs an empty, invalid QrCode instance.&]
[s3; &]
[ {{10000F(128)G(128)@1 [s0;%% [* Public Method List]]}}&]
[s3; &]
[s5;:Upp`:`:QrCode`:`:Clear`(`): [@(0.0.255) void] [* Clear]()&]
[s2;%% Clears the encoded matrix and resets the object to an invalid 
state.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:QrCode`:`:Encode`(const String`&`,EccLevel`): [@(0.0.255) bool] 
[* Encode]([@(0.0.255) const] String[@(0.0.255) `&] [*@3 text], EccLevel 
[*@3 ecc] [@(0.0.255) `=] ECC`_M)&]
[s2;%% Encodes [%-*@3 text] in ISO/IEC 18004 Byte mode using error 
correction level [%-*@3 ecc], automatically selecting the smallest 
version ([C@5 1..40]) that fits the payload and applying the lowest`-penalty 
mask pattern. Returns true on success, or false if [%-*@3 text] 
exceeds maximum capacity for [%-*@3 ecc] or [%-*@3 ecc] is out of 
range.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:QrCode`:`:IsValid`(`)const: [@(0.0.255) bool] [* IsValid]() 
[@(0.0.255) const]&]
[s5;:Upp`:`:QrCode`:`:operator bool`(`)const: [@(0.0.255) explicit] 
operator [@(0.0.255) bool]() [@(0.0.255) const]&]
[s2;%% Returns true if the instance holds a valid encoded QR symbol 
(version [C@5 1..40]).&]
[s3; &]
[s4; &]
[s5;:Upp`:`:QrCode`:`:GetVersion`(`)const: [@(0.0.255) int] [* GetVersion]() 
[@(0.0.255) const]&]
[s2;%% Returns the ISO/IEC 18004 symbol version ([C@5 1..40])), or 
[C@5 0] if invalid.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:QrCode`:`:GetSize`(`)const: [@(0.0.255) int] [* GetSize]() 
[@(0.0.255) const]&]
[s2;%% Returns the matrix width and height in modules ([C@5 17 `+ 4 
`* version], ranging from [C@5 21 ]to [C@5 177]), or [C@5 0 ]if invalid. 
.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:QrCode`:`:GetModule`(int`,int`)const: [@(0.0.255) bool] 
[* GetModule]([@(0.0.255) int] [*@3 x], [@(0.0.255) int] [*@3 y]) [@(0.0.255) const]&]
[s5;:Upp`:`:QrCode`:`:operator`(`)`(int`,int`)const: [@(0.0.255) bool] 
[* operator]()([@(0.0.255) int] [*@3 x], [@(0.0.255) int] [*@3 x]) [@(0.0.255) const]&]
[s2;%% Returns true if the module at column [%-*@3 x] and row [%-*@3 y] 
is dark, or false if light or outside [C@5 0..GetSize() `- 1].&]
[s3; &]
[s4; &]
[s5;:Upp`:`:QrCode`:`:WriteSvg`(Stream`&`,const Style`&`)const: [@(0.0.255) bool] 
[* WriteSvg](Stream[@(0.0.255) `&] [*@3 out], [@(0.0.255) const] Style[@(0.0.255) `&] 
[*@3 style] [@(0.0.255) `=] Style()) [@(0.0.255) const]&]
[s2;%% Writes a complete XML/SVG document representing the QR code 
to [%-*@3 out] stream using [%-*@3 style]. Returns true if the QR 
code is valid and all bytes were flushed without stream errors.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:QrCode`:`:ToSvg`(const Style`&`)const: String [* ToSvg]([@(0.0.255) const] 
Style[@(0.0.255) `&] [*@3 style] [@(0.0.255) `=] Style()) [@(0.0.255) const]&]
[s2;%% Renders the QR code as an SVG document in memory using [%-*@3 style], 
returning a void String if invalid.&]
[s3; &]
[s4; &]
[s5;:Upp`:`:QrCode`:`:GetMaxCapacity`(EccLevel`): [@(0.0.255) static] 
[@(0.0.255) int] [* GetMaxCapacity](EccLevel [*@3 ecc] [@(0.0.255) `=] 
ECC`_M)&]
[s2;%% [%- Returns the maximum byte payload capacity (Version 40) supported 
at error correction level ][%-C ecc][%-  (][%-C@5 2953][%- , ][%-C@5 2331][%- , 
][%-C@5 1663][%- , or ][%-C@5 1273 ][%- bytes), or ][%-C@5 0 ][%- if ][%-*@3 ecc].&]
[s0;%% ]]