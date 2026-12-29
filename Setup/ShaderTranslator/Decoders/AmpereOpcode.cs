namespace ShaderTranslator.Decoders
{
    static class AmpereOpcode
    {
        public const int Ald = 0x321;
        public const int Ast = 0x322;
        public const int Atomg = 0x9A8;
        public const int AtExit = 0x357;
        public const int AtExitUniform = 0x957;
        public const int Bra = 0x947;
        public const int Break = 0x942;
        public const int Bssy = 0x945;
        public const int Brx = 0x949;
        public const int Bsync = 0x941;
        public const int Call = 0x944;
        public const int Cs2r = 0x805;
        public const int Depbar = 0x91A;
        public const int Exit = 0x94D;
        public const int Ipa = 0x326;
        public const int Isberd = 0x923;
        public const int Kill = 0x95B;
        public const int Ldc = 0xB82;
        public const int Ldg = 0x381;
        public const int LdgUniform = 0x981;
        public const int Ldl = 0x983;
        public const int Lepc = 0x34E;
        public const int Nop = 0x918;
        public const int Out = 0x324;
        public const int Plop3 = 0x81C;
        public const int R2ur = 0x3C2;
        public const int S2r = 0x919;
        public const int Shfl = 0x589;
        public const int Stg = 0x386;
        public const int StgUniform = 0x986;
        public const int Stl = 0x387;
        public const int Suatom = 0x593;
        public const int Suld = 0xB97;
        public const int Sust = 0xB9B;
        public const int Tex = 0xB60;
        public const int Tld = 0xB66;
        public const int Tld4 = 0xB63;
        public const int Uldc = 0xAB9;
        public const int UldcIndexed = 0xABB;
        public const int UmovReg = 0xC82;
        public const int Uvote = 0x886;
        public const int Warpsync = 0x948;

        public const int TextureCbufSlot = 2;

        public const int AluUniformStart = 0x080;
        public const int AluUniformEnd = 0x0C0;

        public const int AluFadd = 0x021;
        public const int AluFfma = 0x023;
        public const int AluFlo = 0x100;
        public const int AluFmnmx = 0x009;
        public const int AluFmul = 0x020;
        public const int AluFrnd = 0x107;
        public const int AluFsel = 0x008;
        public const int AluFset = 0x00A;
        public const int AluFsetp = 0x00B;
        public const int AluF2i = 0x105;
        public const int AluHadd2 = 0x030;
        public const int AluIadd3 = 0x010;
        public const int AluImad = 0x024;
        public const int AluImnmx = 0x017;
        public const int AluIsetp = 0x00C;
        public const int AluI2f = 0x106;
        public const int AluI2fp = 0x045;
        public const int AluLea = 0x011;
        public const int AluLop3 = 0x012;
        public const int AluMov = 0x002;
        public const int AluMufu = 0x108;
        public const int AluPopc = 0x109;
        public const int AluPrmt = 0x016;
        public const int AluR2p = 0x004;
        public const int AluSel = 0x007;
        public const int AluShf = 0x019;
        public const int AluUiadd3 = 0x090;
        public const int AluUimad = 0x0A4;
        public const int AluUisetp = 0x08C;
        public const int AluUlea = 0x091;
        public const int AluUlop3 = 0x092;
        public const int AluUmov = 0x082;
        public const int AluUsel = 0x087;
        public const int AluUshf = 0x099;
    }
}
