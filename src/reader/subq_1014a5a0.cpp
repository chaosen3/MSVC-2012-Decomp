// build: ltcg
// RdrFunction (reader.obj): reads a call, or an intrinsic, from the front end's expressions: makes its tuple, reads the
// arguments and hangs them in, and leaves the result on the reader's stack.
// Members without a public name are named after what this function does with them, or after their offset.
enum tagMEMPOOL { MP_HEAP = 0 };
enum TyBaseType { TY_FLOAT = 5, TY_STRUCT = 6, TY_VECTOR = 7 };
enum { RFT_NORMAL = 0, RFT_CONSTRUCTOR = 1, RFT_VIRTUAL = 2, RFT_THUNK = 4 };
enum p1opcodes_e { P1_ADD = 2, P1_INTRIN = 0x40, P1_ARG = 0x55, P1_CALL_BD = 0xbd };

// Tuple::kind
enum { KIND_REG = 1, KIND_VAR = 2, KIND_SYMBOL = 4, KIND_INDIR = 6, KIND_INT = 7, KIND_REGSET = 0xa, KIND_PAS = 0xb,
       KIND_CALL = 0xe, KIND_INTRINSIC = 0x12, KIND_BLOCK = 0x19 };
// Tuple::opcode
enum { OP_INTCONST = 0x4f7, OP_REG = 0x4fb, OP_ARGUMENT = 0x50d, OP_ASSIGN = 0x510, OP_BLOCK_ARGUMENT = 0x524,
       OP_BLOCK_ASSIGN = 0x525, OP_ADD = 0x52c, OP_CALL = 0x545, OP_EXIT = 0x54e, OP_INTRINSIC = 0x553, OP_POPSTATE = 0x57a,
       OP_BLOCK = 0x591 };

class TupleType {
public:
    unsigned bits;                                      // bits 0..11: the size, 12..16: the base type
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned Size() const { return bits & 0xfff; }
    __forceinline unsigned short ShortSize() const { return (unsigned short)bits & 0xfff; }
    __forceinline bool IsBlock() const { return BaseType() == TY_STRUCT || BaseType() == TY_VECTOR; }
    __forceinline bool IsNonVectorBlock() const { TupleType t(*this); return t.IsBlock() && t.BaseType() != TY_VECTOR; }
    __forceinline bool operator==(const TupleType &other) const { return bits == other.bits; }
};

class Tuple;
struct tagILMAP;
struct tagRICHTYPE;
struct tagSYMTAB;
struct tagSYMBOL;
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *symbol;                                  // 0x04
};
struct tagSYM {
    TupleType type;                                     // 0x00
    tagSYMBOL *symbol;                                  // 0x04
    unsigned char kind;                                 // 0x08, 3: a temporary
    unsigned char field_9[2];
    unsigned char flags_b;                              // 0x0b
    tagSYMLIST *symbols;                                // 0x0c
    int field_10[2];
    Tuple *definition;                                  // 0x18
    int field_1c[2];
    int size;                                           // 0x24
};

// What is known of a function from its callees (dbg.obj).
class BottomUpInformation {
    char field_0[0x3a];
    unsigned char : 3;
    unsigned char ipIsNoReturn : 1;                     // 0x3a
    unsigned char : 4;
public:
    static bool IsReadDeterministic(tagSYMBOL *);
    template<bool Inlined> bool get_ipIsNoReturn();
};
struct tagCALLGRAPHNODE {
    int field_0;
    tagSYMBOL *symbol;                                  // 0x04
    char field_8[0x48];
    BottomUpInformation bottomUp;                       // 0x50
    char field_8b[0xb3 - 0x8b];
    unsigned char flags_b3;                             // 0xb3
    char field_b4[0xf6 - 0xb4];
    unsigned short callSites;                           // 0xf6
};
struct SymMetadata {
    char field_0[0x14];
    signed char kind;                                   // 0x14
};
#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    char *name;                                         // 0x04
    char field_8[0x18];
    unsigned flags;                                     // 0x20
    int field_24;
    unsigned hash;                                      // 0x28
    char field_2c[8];
    unsigned char kind;                                 // 0x34, 4: a function
    unsigned char field_35;
    unsigned char flags_36;                             // 0x36
    char field_37[4];
    unsigned bits;                                      // 0x3b
    char field_3f[0xd];
    union {
        unsigned flags_4c;                              // 0x4c
        struct {
            unsigned : 4;
            unsigned attr4 : 1;
            unsigned attr5 : 1;
            unsigned : 26;
        };
    };
    char field_50[4];
    SymMetadata *metadata;                              // 0x54
    tagCALLGRAPHNODE *node;                             // 0x58
    unsigned flags_5c;                                  // 0x5c

    // A bit as a value, not a test of the member.
    __forceinline unsigned Bit(int bit) { unsigned value = (bits >> bit) & 1; return value; }
};
#pragma pack(pop)

struct tagFUNC {
    tagSYMBOL *symbol;                                  // 0x00
    char field_4[0x14];
    tagSYMTAB *symtab;                                  // 0x18
    char field_1c[0xe4 - 0x1c];
    union {
        unsigned flags_e4;                              // 0xe4
        unsigned char flags_e4_b;
    };
};
struct tagNODE {
    int op;                                             // 0x00
    TupleType type;                                     // 0x04
    int id;                                             // 0x08
    unsigned short flags;                               // 0x0c, 0x1000: a managed pointer
    unsigned size;                                      // 0x10
    char field_14[0x18];
    unsigned char convention;                           // 0x2c
};
struct tagTUPSTACK {
    tagTUPSTACK *next;                                  // 0x00
    Tuple *head;                                        // 0x04
    Tuple *tail;                                        // 0x08
    int field_c;
    Tuple *list;                                        // 0x10
    tagTUPSTACK *prelist;                               // 0x14
    tagTUPSTACK *postlist;                              // 0x18
};

#pragma pack(push, 4)                                   // the value does not align the tuple
class Tuple {
    virtual int virtual_function_to_aid_debuggability();
    static void *operator new(unsigned size, tagMEMPOOL pool);
public:
    typedef void (*Insert)(Tuple *, Tuple *);
    Tuple *next;                                        // 0x04
    unsigned long opcode;                               // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d, 1: an instruction
    unsigned char allocationFlags;                      // 0x0e
    unsigned char condition;
    TupleType type;                                     // 0x10
    int field_14;
    Tuple *prev;                                        // 0x18
    unsigned operandFlags;                              // 0x1c
    unsigned short line;                                // 0x20
    unsigned short field_22;
    union { tagSYM *sym; tagSYMBOL *symbol; unsigned short untyped; };  // 0x24
    union {
        __int64 value;                                  // 0x28
        struct {
            union { tagSYM *reg; unsigned short number; };
            Tuple *exit;                                // 0x2c, the jump behind a call that does not return
        };
    };
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34

    __forceinline Tuple(unsigned char k) : kind(k) {}
    template<class T> static __forceinline T *New(unsigned size) { return ::new (operator new(size, MP_HEAP)) T; }

    unsigned char get_kind();
    static Tuple *AppendDst(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static void AppendSrcInstrMemRefRegs(Tuple *);
    static void AppendSrcMemRefRegs(Tuple *, Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static __int64 FixIval(__int64, TupleType);
    static void Free(Tuple *);
    static void FreeList(Tuple *);
    static tagSYMBOL *GetCallFeSym(Tuple *);
    static Tuple *GetListTail(Tuple *);
    static Tuple *GetListTailBeforeVolatilePas(Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *InsertBeforeSrc(Tuple *, Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeCall(unsigned long, TupleType, Tuple *, Tuple *, unsigned char, Insert, Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, unsigned short, Insert,
                                Tuple *);
    static Tuple *MakeTmpIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, unsigned short, Insert,
                                   Tuple *);
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, Insert, Tuple *);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeUserVar(tagSYMBOL *);
    static void MarkAsManagedPtrType(Tuple *);
    static unsigned char QuerySideEffectHelper(Tuple *, unsigned char);
    static Tuple *ReplaceDst(Tuple *, Tuple *, Tuple *);
    static void SetManagedInfoFromTuple(Tuple *, Tuple *);
    static void Unlink(Tuple *);
    static Tuple *UseLeaf(Tuple *);
};
// A call or an intrinsic; the two share what is read here.
class CallTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    int field_38;
    tagSYMBOL *helper;                                  // 0x3c, the function to call, chosen by the front end
    unsigned char convention;                           // 0x40
    unsigned char hasCopiedArgument : 1;                // 0x41
    unsigned char : 1;
    unsigned char calleeChecked : 1;
    unsigned char : 5;
    unsigned char field_42;
    unsigned char field_43_0 : 1;                       // 0x43
    unsigned char isVirtual : 1;
    unsigned char attr5 : 1;
    unsigned char attr4 : 1;
    unsigned char : 4;
    int siteType;                                       // 0x44, the type of the function for the debugger
    unsigned short intrinsic;                           // 0x48
    unsigned short field_4a;
    unsigned short callSite;                            // 0x4c
    unsigned short field_4e;

    __forceinline CallTuple() : Tuple(KIND_CALL) {}
};
class RegTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    __forceinline RegTuple() : Tuple(KIND_REG) {}
};
class IntConstTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    __forceinline IntConstTuple() : Tuple(KIND_INT) {}
};
class BlockTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    __forceinline BlockTuple() : Tuple(KIND_BLOCK) {}
};
#pragma pack(pop)

struct tagMOD {
    char field_0[0x394];
    union {
        unsigned flags_394;                             // 0x394
        struct { char field_394[2]; unsigned char flags_396; };
    };
    unsigned char flags_398;                            // 0x398
};
struct MapEntry {                                       // of the thread's map of front-end symbols
    MapEntry *next;
    tagSYMBOL *symbol;                                  // 0x04
    tagSYM *sym;
    unsigned char : 1;                                  // 0x0c
    unsigned char isBottomUpSafe : 1;
    unsigned char : 6;
};
struct ReaderState {                                    // names count from the start of the thread's block
    char field_8[0x6ec - 8];
    int field_6ec;                                      // 0x6ec
    char field_6f0[0x7ac - 0x6f0];
    Tuple *freeRegTuples;                               // 0x7ac
    char field_7b0[0x7cc - 0x7b0];
    Tuple *freeBlockTuples;                             // 0x7cc
    char field_7d0[0x83c - 0x7d0];
    Tuple *freeCallTuples;                              // 0x83c
    char field_840[0x850 - 0x840];
    tagMOD *module;                                     // 0x850
    int field_854;
    MapEntry *symbols[0x400];                           // 0x858
    char field_1858[0xdca0 - 0x1858];
    TupleType pointerType;                              // 0xdca0
    char field_dca4[0xdcbc - 0xdca4];
    unsigned short line;                                // 0xdcbc
    char field_dcbe[0xdcd0 - 0xdcbe];
    tagFUNC *func;                                      // 0xdcd0
    char field_dcd4[0xdce0 - 0xdcd4];
    int field_dce0;                                     // 0xdce0
    char field_dce4[0xdd00 - 0xdce4];
    int field_dd00;                                     // 0xdd00
    char field_dd04[0xdd24 - 0xdd04];
    tagSYMBOL *funcSymbol;                              // 0xdd24
    char field_dd28[0xdd30 - 0xdd28];
    int field_dd30;                                     // 0xdd30
    char field_dd34[0x108c4 - 0xdd34];
    unsigned blockSize;                                 // 0x108c4
    Tuple *exitLabel;                                   // 0x108c8
    unsigned char exitUsed;                             // 0x108cc
    char field_108cd[0x108e8 - 0x108cd];
    tagTUPSTACK *freeEntries;                           // 0x108e8
    char field_108ec[0x11580 - 0x108ec];
    int field_11580;                                    // 0x11580
    unsigned callSites;                                 // 0x11584
    char field_11588[0x123f4 - 0x11588];
    int managed;                                        // 0x123f4
    char field_123f8[0x12418 - 0x123f8];
    unsigned flags_12418;                               // 0x12418
};
struct ThreadState {
    char field_0[8];
    ReaderState reader;
};
__declspec(thread) ThreadState tls_0;
// The assertion keeps the pointer a value of its own, so the field is read at an offset from it.
static __forceinline ReaderState *State()
{
    ReaderState *state = &tls_0.reader;
    __assume(state != 0);
    return state;
}

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<int, ValidateNoWorkerWrite> DebugCallSiteInfo;
extern AccessControlled<int, ValidateNoWorkerWrite> DeferredDiagnosticPragma;
extern AccessControlled<int, ValidateNoWorkerWrite> ECGBuilt;
extern AccessControlled<int, ValidateNoWorkerWrite> NoExtraOPextractOnOPmfunc;
extern AccessControlled<int, ValidateNoWorkerWrite> WpaBUPass;
namespace TypeSystem {
    class Builder { public: int field_0; };
    extern AccessControlled<Builder *, ValidateNoWorkerWrite> builder;
}
struct tagINTR_INFO {
    __int64 flags;                                      // 0x00, bits 0..3: the class
    int field_8[2];
    unsigned char flags_10;                             // 0x10, 0x20: the arguments come in reverse
    char field_11[7];
};
extern const tagINTR_INFO Intrin_attrs[];
extern const unsigned short Expdat_nodeattrib[];
extern TupleType g_103ea4b0;                            // a pointer
extern TupleType g_103ea4b8;                            // void
extern TupleType g_103ea4bc;                            // an int
extern TupleType g_103ea4cc;                            // no type

__forceinline void *operator new(unsigned, void *p) { return p; }
extern "C" void *__cdecl memset(void *, int, unsigned);
extern "C" int __cdecl strcmp(const char *, const char *);
#pragma intrinsic(strcmp)
char *getmem(unsigned pool, unsigned size);
__declspec(noreturn) void __cdecl fatal(int, ...);
bool CompilingDynamicInitializer();
void ECGAddVirtualCallSite(tagCALLGRAPHNODE *, tagRICHTYPE *, long, tagSYMBOL *, unsigned short);
int IsDPWrappedIntrinsic(Tuple *);
unsigned long MapOpcode(unsigned long);
int MdmHoistIntrinsicCalls(unsigned short);
TupleType MscGetIntrinReturnType(int);
int MscHoistIntrinTuple(Tuple *);
Tuple *MscProcessIntrinsic(tagFUNC *, Tuple *);
tagSYM *SymMakeTmpReg(TupleType);
void SymSetSyDef(tagSYM *, Tuple *);
Tuple *fix_function_popstate_early_ivmbarg(Tuple *, Tuple *, int, int, tagFUNC *);
tagSYMBOL *newnametab(tagSYMTAB *, unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long, unsigned char);

// noalias: these callees get the address of a local of RdrFunction. The original keeps the value of `stack` in a second
// slot over other calls, so it knew that they do not keep the address.
__declspec(noalias) Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);
void RdrAppendPostList(tagTUPSTACK *);
__declspec(noalias) void RdrBinaryOp(tagTUPSTACK **, unsigned long, int);
__declspec(noalias) void RdrBinaryOps(tagTUPSTACK **, p1opcodes_e);
__declspec(noalias) void RdrEmitPostList(tagTUPSTACK **, tagNODE *);
Tuple *RdrExtract(tagTUPSTACK *, TupleType, unsigned long, unsigned short, unsigned char);
void RdrFixLdObjArgs(tagTUPSTACK *);
Tuple *RdrGetTuples(tagILMAP *, tagFUNC *, tagTUPSTACK **, Tuple *, int, int);
TupleType RdrGetUnextractType(Tuple *);
__declspec(noalias) void RdrHoistMbAssign(tagTUPSTACK **);
void RdrHoistTupStack(tagTUPSTACK *);
void RdrProcessMbArg(tagTUPSTACK *, tagFUNC *);
__declspec(noalias) int RdrProcessPushState(Tuple *, int *, tagFUNC *);
Tuple *RdrRegenTupVal(tagTUPSTACK *);
tagTUPSTACK *RdrRevArgs(tagTUPSTACK *);
Tuple *RdrStrParam(tagFUNC *, Tuple *, unsigned long, tagNODE *);
Tuple *RdrTopStackDst(tagTUPSTACK *, int, TupleType);
__declspec(noalias) void RdrTopStackMerge(tagTUPSTACK **, Tuple **, Tuple **, int);
__declspec(noalias) Tuple *RdrTupStackPop(tagTUPSTACK **);
__declspec(noalias) void RdrTupStackPush(tagTUPSTACK **, Tuple *);
__declspec(noalias) Tuple *RdrUnextract(tagTUPSTACK *, unsigned char *, unsigned char *);

// ---- bodies of small functions of the DLL that are in line here ----

// Whether the kind is one of a set, as the mask itself: returned this way, c2 keeps the full-width `and`
// (docs/codegen.md).
static __forceinline int IsKind(Tuple *t, int kinds)
{
    int mask = (1 << t->kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline Tuple *DefinitionOf(tagSYM *sym)
{
    __assume(sym != 0);
    return sym->definition;
}
static __forceinline int HasDefinition(Tuple *leaf) { return IsKind(leaf, 6) && DefinitionOf(leaf->sym); }
static __forceinline unsigned short IntrinsicOf(Tuple *t)
{
    __assume(t != 0);
    return ((CallTuple *)t)->intrinsic;
}
static __forceinline unsigned short UntypedOf(Tuple *t)
{
    __assume(t != 0);
    return t->untyped;
}
static __forceinline int IsFunctionSym(tagSYMBOL *s)
{
    int kind = s->kind;
    __assume(kind < 0x40);
    return kind == 4;
}
static __forceinline unsigned HasFunctionBit15(tagSYMBOL *s)
{
    int kind = s->kind;
    __assume(kind < 0x40);
    return kind == 4 && s->Bit(15);
}
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}
static __forceinline unsigned char ConventionOf(CallTuple *c)
{
    unsigned char conv = c->convention;
    __assume(c != 0);
    return conv;
}
static __forceinline signed char MetadataKindOf(SymMetadata *m)
{
    signed char k = m->kind;
    __assume(m != 0);
    return k;
}
static __forceinline unsigned long OpcodeOf(Tuple *t)
{
    unsigned long op = t->opcode;
    __assume(t != 0);
    return op;
}
// Is it a size that a register can hold: 1, 2, 4 or 8 bytes?
template<class T> static __forceinline bool IsRegisterSize(T size) { return size != 0 && size <= 8 && !(size & (size - 1)); }

// Tuple::InsertListAfter (0x100bd910): `tail` is the last tuple of the list, if the caller knows it.
template<int SITE> static __forceinline void LinkListAfter(Tuple *where, Tuple *list, Tuple *tail)
{
    Tuple *after = where->next;
    where->next = list;
    list->prev = where;
    if (!after)
        return;
    if (!tail) {
        tail = list;
        while (Tuple *next = tail->next)
            tail = next;
    }
    tail->next = after;
    after->prev = tail;
}
__declspec(noinline) void Tuple::InsertListAfter(Tuple *where, Tuple *list, Tuple *tail)
{
    LinkListAfter<0>(where, list, tail);
}
// Invented: a second caller, so that the link does not fold the constant 0 into InsertListAfter.
void SpliceWithTail(Tuple *where, Tuple *list, Tuple *tail) { Tuple::InsertListAfter(where, list, tail); }

// Puts a list behind the code of a stack entry, in line and with the call.
static __forceinline void AppendList(tagTUPSTACK *entry, Tuple *list)
{
    LinkListAfter<0>(entry->tail, list, 0);
    entry->tail = list;
}
static __forceinline void AppendListCall(tagTUPSTACK *entry, Tuple *list)
{
    Tuple::InsertListAfter(entry->tail, list, 0);
    entry->tail = list;
}

template<class T, unsigned Size> static __forceinline T *AllocateTuple(Tuple *&freeList)
{
    Tuple *p = freeList;
    if (p) {
        freeList = p->next;
        memset(p, 0, Size);
    } else {
        p = (Tuple *)getmem(MP_HEAP, Size);
    }
    __assume(p != 0);
    p->allocationFlags |= 1;
    return ::new (p) T;
}

// A register operand for a symbol, from the thread's free list.
static __forceinline Tuple *MakeReg(TupleType type)
{
    tagSYM *sym = SymMakeTmpReg(type);
    RegTuple *t = AllocateTuple<RegTuple, 0x2c>(State()->freeRegTuples);
    t->opcode = OP_REG;
    t->type = type;
    t->sym = sym;
    t->reg = sym;
    return t;
}
// Tuple::MakeTmpUnary (0x100c0170).
static __forceinline Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src, Tuple::Insert insert, Tuple *where)
{
    Tuple *tmp = MakeReg(type);
    Tuple *t = Tuple::MakeUnary(opcode, type, tmp, src, insert, where);
    tmp->sym->definition = t;
    return t;
}
// Adds the base and index registers of every memory reference in an operand list to the instruction's sources.
template<int SITE> static __forceinline void AppendMemRefRegs(Tuple *t, Tuple *list)
{
    for (; list; list = list->next)
        if (IsKind(list, 0x60) && !(list->operandFlags & 0x8000))
            Tuple::AppendSrcMemRefRegs(t, list);
}
// Tuple::GetCallFeSym (0x100e16d0): the front end's symbol behind a callee.
static __forceinline tagSYMBOL *IndirectSymbol(Tuple *callee)
{
    if (IsKind(callee, 0x1e)) {
        tagSYMBOL *symbol = callee->sym->symbols->symbol;
        if (symbol && symbol->Bit(10))
            return symbol;
    }
    return 0;
}
static __forceinline tagSYMBOL *GetCallFeSym(Tuple *callee)
{
    if (callee->kind == KIND_SYMBOL)
        return callee->symbol;
    if (IsKind(callee, 0x1e)) {
        tagSYMBOL *symbol = callee->sym->symbols->symbol;
        if (symbol && symbol->Bit(10))
            return symbol;
    }
    return 0;
}
// Two bits of the called function's symbol go into the call.
static __forceinline void CopyAttributes(CallTuple *call, tagSYMBOL *symbol)
{
    int a5;
    if (symbol->attr5)
        a5 = 1;
    else
        a5 = 0;
    call->attr5 = a5;
    unsigned raw = symbol->flags_4c;
    unsigned attr4 = ((unsigned)(unsigned char)raw >> 4) & 1;
    __assume(attr4 <= 1);
    call->attr4 = attr4;
}
static __forceinline void CopyAttributesDevirt(CallTuple *call, tagSYMBOL *symbol)
{
    unsigned raw = symbol->flags_4c;
    unsigned attr5 = ((unsigned)(unsigned char)raw >> 5) & 1;
    __assume(attr5 <= 1);
    call->attr5 = attr5;
    int a4;
    if (symbol->attr4)
        a4 = 1;
    else
        a4 = 0;
    call->attr4 = a4;
}
// Tuple::MakeCall (0x10047c20). The copy with a result has the opcode's mapping and the walk over the operands in line.
template<bool HasResult> unsigned long CallOpcode(unsigned long opcode);
template<> __forceinline unsigned long CallOpcode<true>(unsigned long opcode) { return opcode; }
template<> __forceinline unsigned long CallOpcode<false>(unsigned long opcode) { return MapOpcode(opcode); }
template<bool HasResult> void AppendOperandRegs(Tuple *call, Tuple *src);
template<> __forceinline void AppendOperandRegs<true>(Tuple *call, Tuple *src)
{
    __assume(src != 0);
    AppendMemRefRegs<0>(call, src);
    AppendMemRefRegs<1>(call, call->dst);
}
template<> __forceinline void AppendOperandRegs<false>(Tuple *call, Tuple *) { Tuple::AppendSrcInstrMemRefRegs(call); }
template<bool HasResult> static __forceinline CallTuple *MakeCall(unsigned long opcode, TupleType type, Tuple *dst, Tuple *callee,
                                                                  unsigned char convention, Tuple::Insert insert, Tuple *where)
{
    CallTuple *call = AllocateTuple<CallTuple, 0x50>(State()->freeCallTuples);
    call->flags |= 1;
    call->opcode = CallOpcode<HasResult>(opcode);
    call->type = type;
    call->convention = convention;
    if (dst)
        call->dst = Tuple::UseLeaf(dst);
    Tuple *src = Tuple::UseLeaf(callee);
    call->src = src;
    tagSYMBOL *symbol = GetCallFeSym(src);
    if (symbol && symbol->kind == 4)
        CopyAttributes(call, symbol);
    AppendOperandRegs<HasResult>(call, src);
    if (insert)
        insert(where, call);
    unsigned line = State()->line;
    call->line = (unsigned short)line;
    return call;
}
// Tuple::MakeTmpCall (0x101ac330).
static __forceinline CallTuple *MakeTmpCall(TupleType type, Tuple *callee, unsigned char convention, Tuple::Insert insert,
                                            Tuple *where)
{
    Tuple *tmp = MakeReg(type);
    CallTuple *call = MakeCall<true>(OP_CALL, type, tmp, callee, convention, insert, where);
    tmp->sym->definition = call;
    return call;
}
// Tuple::MakeTmpIntrinsic (0x10175340) without operands.
static __forceinline Tuple *MakeTmpIntrinsic(TupleType type, unsigned short number, Tuple::Insert insert, Tuple *where)
{
    tagSYM *sym = SymMakeTmpReg(type);
    Tuple *tmp = Tuple::New<RegTuple>(0x2c);
    tmp->opcode = MapOpcode(OP_REG);
    tmp->type = type;
    tmp->sym = sym;
    tmp->reg = sym;
    Tuple *t = Tuple::MakeIntrinsic(OP_INTRINSIC, type, tmp, 0, 0, 0, 0, number, insert, where);
    tmp->sym->definition = t;
    return t;
}
// Tuple::MakeIntConst (0x100ae7a0).
static __forceinline Tuple *MakeIntConst(TupleType type, __int64 value)
{
    IntConstTuple *t = Tuple::New<IntConstTuple>(0x30);
    t->opcode = OP_INTCONST;
    t->type = type;
    t->value = Tuple::FixIval(value, type);
    return t;
}
// Tuple::MakeBlock (0x100be380).
static __forceinline Tuple *MakeBlock()
{
    BlockTuple *t = AllocateTuple<BlockTuple, 0x34>(State()->freeBlockTuples);
    t->line = 0;
    t->opcode = OP_BLOCK;
    return t;
}

// Tuple::AppendSrc (0x100bebc0) and what it uses.
template<int SITE> static __forceinline bool IsAuxiliary(Tuple *t)
{
    return (IsKind(t, 0xffe) && (t->operandFlags & 0x80)) || t->kind == KIND_PAS || t->kind == KIND_REGSET;
}
template<int SITE> static __forceinline Tuple *LastBeforeAuxiliary(Tuple *list)
{
    while (list) {
        Tuple *following = list->next;
        if (!following || IsAuxiliary<SITE>(following))
            return list;
        list = list->next;
    }
    return 0;
}
template<int SITE> static __forceinline Tuple *TailBeforeAuxiliaries(Tuple *list)
{
    Tuple *tail;
    if (!list || IsAuxiliary<1>(list))
        tail = 0;
    else
        tail = LastBeforeAuxiliary<SITE>(list);
    return tail;
}
template<int SITE> static __forceinline void AppendSrc(Tuple *t, Tuple *src)
{
    Tuple *leaf = src;
    if (IsKind(src, 0xffe))
        leaf = Tuple::UseLeaf(src);
    Tuple *rest = t->src;
    Tuple *after;
    if ((IsKind(leaf, 0xffe) && (leaf->operandFlags & 0x80)) || leaf->kind == KIND_PAS || leaf->kind == KIND_REGSET) {
        if (KindOf(t) == KIND_CALL && (leaf->kind != KIND_PAS || !(leaf->operandFlags & 0x100)))
            after = Tuple::GetListTailBeforeVolatilePas(rest);
        else
            after = Tuple::GetListTail(rest);
    } else if (KindOf(t) == KIND_CALL && KindOf(leaf) == KIND_REG && leaf->reg && leaf->reg->kind == 1) {
        after = Tuple::GetListTailBeforeVolatilePas(rest);
    } else {
        after = TailBeforeAuxiliaries<SITE>(rest);
    }
    if (after) {
        rest = after->next;
        after->next = leaf;
    } else {
        t->src = leaf;
    }
    if (IsKind(leaf, 0x60) && !(leaf->operandFlags & 0x8000))
        Tuple::AppendSrcMemRefRegs(t, leaf);
    if (rest) {
        Tuple *next;
        while ((next = leaf->next) != 0)
            leaf = next;
        leaf->next = rest;
    }
}

// RdrTupStackPop (0x10113740).
template<int SITE> static __forceinline Tuple *PopStack(tagTUPSTACK **stack)
{
    tagTUPSTACK *s = *stack;
    Tuple *list = s->head->next;
    if (list)
        list->prev = 0;
    *stack = s->next;
    if (s->list)
        Tuple::FreeList(s->list);
    s->head->next = 0;
    s->tail = s->head;
    s->next = State()->freeEntries;
    State()->freeEntries = s;
    return list;
}
// RdrTopStackMerge (0x10176540).
template<int SITE> static __forceinline void MergeTop(tagTUPSTACK **stack, Tuple **left, Tuple **right, int keepValues)
{
    if (!keepValues)
        *right = RdrTopStackDst(*stack, 0, g_103ea4cc);

    Tuple *tail = (*stack)->tail;
    tagTUPSTACK *pre = (*stack)->prelist;
    (*stack)->prelist = 0;
    tagTUPSTACK *post = (*stack)->postlist;
    (*stack)->postlist = 0;
    Tuple *code = PopStack<SITE>(stack);

    if (!keepValues)
        *left = RdrTopStackDst(*stack, 0, g_103ea4cc);

    tagTUPSTACK *s = *stack;
    tagTUPSTACK *p = s->prelist;
    if (!p) {
        s->prelist = pre;
    } else if (pre) {
        for (; p->next; p = p->next) {
        }
        p->next = pre;
    }
    if (post) {
        s = *stack;
        p = s->postlist;
        s->postlist = post;
        if (p) {
            for (; post->next; post = post->next) {
            }
            post->next = p;
        }
    }
    if (code) {
        LinkListAfter<SITE + 1>((*stack)->tail, code, 0);
        (*stack)->tail = tail;
    }
}

// BottomUpInformation::IsReadDeterministic (0x1010bde0).
static __forceinline bool ReadDeterministic(tagSYMBOL *symbol)
{
    ReaderState *state = &tls_0.reader;
    if (!state || !state->field_6ec || CompilingDynamicInitializer())
        return true;
    MapEntry *entry = State()->symbols[symbol->hash & 0x3ff];
    while (entry && entry->symbol != symbol)
        entry = entry->next;
    if (!entry)
        return false;
    int safe = entry->isBottomUpSafe;
    return safe ? true : false;
}
template<bool Inlined> bool IsDeterministic(tagSYMBOL *symbol);
template<> __forceinline bool IsDeterministic<true>(tagSYMBOL *symbol) { return ReadDeterministic(symbol); }
template<> __forceinline bool IsDeterministic<false>(tagSYMBOL *symbol) { return BottomUpInformation::IsReadDeterministic(symbol); }
// 0x101094d0 with CanReadRealValue (0x1010ae90).
template<bool Inlined> __forceinline bool BottomUpInformation::get_ipIsNoReturn()
{
    tagCALLGRAPHNODE *node = (tagCALLGRAPHNODE *)((char *)this - 0x50);
    if (!CGnodes.value || State()->field_dd00)
        return false;
    if (!IsDeterministic<Inlined>(node->symbol))
        return false;
    return ipIsNoReturn;
}
// Is it a function that never returns?
template<bool Inlined> static __forceinline bool IsNoReturn(tagSYMBOL *function)
{
    if (function->flags & 0x80)
        return true;
    if (function->kind == 4 && function->Bit(15)) {
        tagCALLGRAPHNODE *node = function->node;
        if (node->bottomUp.get_ipIsNoReturn<Inlined>())
            return true;
    }
    return false;
}
// InDPStubProcessing (p2dpc.obj).
static __forceinline int InDPStubProcessing()
{
    if (State()->funcSymbol && (State()->funcSymbol->flags_5c & 0x8000000))
        return 1;
    return 0;
}

// ---- parts of this function ----

// Is there an intrinsic 0xde in the code below the top of the stack?
static __forceinline int HasPendingCopy(tagTUPSTACK *stack)
{
    int found = 0;
    for (tagTUPSTACK *s = stack->next; s; s = s->next)
        for (Tuple *t = s->head; t; t = t->next)
            if (t->kind == KIND_INTRINSIC && IntrinsicOf(t) == 0xde)
                found = 1;
    return found;
}
// Does the library's function have to be there although the intrinsic may be expanded?
static __forceinline bool NeedsFunction(int intrinsic)
{
    if (DeferredDiagnosticPragma.value)
        return !(Intrin_attrs[intrinsic].flags & 0x10000000);
    __int64 flags = Intrin_attrs[intrinsic].flags;
    if ((flags & 0x1c000000) || (flags & 0x4000000)) {
        switch (intrinsic) {
        case 0xdc: case 0xdd: case 0x221:
            return !(State()->module->flags_398 & 1);
        case 0x222:
            return true;
        default:
            flags &= 0xf;
            return flags == 1 || flags == 2 || flags == 4 || flags == 5 || flags == 3 || flags == 6 || flags == 7;
        }
    }
    return true;
}
// Can the code of a post list wait until after the call?
static __forceinline tagTUPSTACK *FirstMustRunPost(tagTUPSTACK *post)
{
    for (; post; post = post->next) {
        Tuple *t;
        for (t = post->head->next; t; t = t->next) {
            if (Tuple::QuerySideEffectHelper(t, 1))
                break;
            int pass = 0;
            for (Tuple *leaf = t->src; leaf || (pass++ == 0 && (leaf = t->dst)); leaf = leaf->next) {
                unsigned char leafKind = leaf->kind;
                if (leafKind == 2 || (leafKind != 0 && leafKind <= 4)) {
                    tagSYM *sym = leaf->sym;
                    unsigned char kind = sym->kind;
                    if (kind != 3 && kind != 4 && kind != 5 && kind != 6)
                        return post;
                    if (sym->symbol && (sym->symbol->flags & 0x2000))
                        return post;
                } else if (leafKind == KIND_INDIR) {
                    return post;
                }
            }
        }
        if (t)
            return post;
    }
    return 0;
}
// Is one of the arguments a block that intrinsic 0xdf copied?
static __forceinline int HasCopiedArgument(Tuple *call)
{
    for (Tuple *arg = call->src; arg; arg = arg->next) {
        if (HasDefinition(arg)) {
            unsigned long defOp = OpcodeOf(DefinitionOf(arg->sym));
            if (defOp == OP_ARGUMENT || defOp == OP_BLOCK_ARGUMENT) {
            Tuple *from = DefinitionOf(arg->sym)->src;
                if (HasDefinition(from) && KindOf(DefinitionOf(from->sym)) == KIND_INTRINSIC &&
                    IntrinsicOf(DefinitionOf(from->sym)) == 0xdf)
                    return 1;
            }
        }
    }
    return 0;
}

// @ 0x1014a5a0 open 81% other: WIP checkpoint (batch 19); forced layout/profile/slot work in progress (Lf=184, Sf=511, pure_slot_diff=22, emu.sh 400/400 0 diffs)
void RdrFunction(tagILMAP *ilmap, tagTUPSTACK **pstack, tagNODE *node, int nest, tagFUNC *func, int funcKind,
                 tagSYMBOL *funcSym, int thisOffset, tagRICHTYPE *devirtType, long devirtOffset, tagSYMBOL *devirtSym)
{
    tagTUPSTACK *stack = *pstack;
    TupleType type = node->type;
    int calleeChecked = 0;
    Tuple *object = 0;                                  // the address of the object, for a member function
    int isVoid = 0;
    int managedPointer = 0;
    if (node->flags & 0x1000)
        managedPointer = 1;

    // The end of an exception state that waits alone in the list before the call is put behind the arguments below.
    Tuple *popState;
    if (stack->prelist && (stack->prelist->tail->flags & 1) && stack->prelist->tail->opcode == OP_POPSTATE &&
        stack->prelist->head->next == stack->prelist->tail)
        popState = RdrTupStackPop(&stack->prelist);
    else
        popState = 0;

    // The function to call, and the object for a member function.
    Tuple *callee;
    Tuple *right;
    unsigned char align, symbolAlign;
    switch (funcKind) {
    case RFT_NORMAL:
        if (((State()->field_dce0 && node->op == P1_ARG) || (Expdat_nodeattrib[node->op] & 0x8000)) && stack->postlist)
            RdrEmitPostList(&stack, node);
        callee = RdrTopStackDst(stack, 0, g_103ea4cc);
        break;
    case RFT_CONSTRUCTOR:
    case RFT_THUNK: {
        AppendList(stack, RdrTopStackDst(stack, 0, g_103ea4cc));
        if (!NoExtraOPextractOnOPmfunc.value)
            RdrUnextract(stack, &align, &symbolAlign);
        if (thisOffset) {
            RdrTupStackPush(&stack, Tuple::MakeIntConst(g_103ea4bc, thisOffset));
            RdrBinaryOps(&stack, P1_ADD);
        }
        if (stack->postlist)
            RdrEmitPostList(&stack, node);
        Tuple *function;
        RdrTopStackMerge(&stack, &function, &right, 0);
        RdrAddCvts(&right, tls_0.reader.pointerType, &stack->tail);
        Tuple *argument = MakeTmpUnary(OP_ARGUMENT, right->type, right, Tuple::InsertListAfter, stack->tail);
        object = argument->dst;
        Tuple::SetManagedInfoFromTuple(object, right);
        stack->tail = argument;
        callee = function;
        break;
    }
    case RFT_VIRTUAL: {
        // Taken apart down to the object and put together again, with the object's address in a temporary.
        Tuple *top = RdrTopStackDst(stack, 0, g_103ea4cc);
        TupleType functionType = top->type;
        AppendListCall(stack, top);
        RdrUnextract(stack, &align, &symbolAlign);
        top = RdrTopStackDst(stack, 0, g_103ea4cc);
        TupleType tableType;
        tableType.bits = RdrGetUnextractType(top).bits;
        AppendListCall(stack, top);
        unsigned char tableAlign;
        RdrUnextract(stack, &tableAlign, &symbolAlign);
        top = RdrTopStackDst(stack, 0, g_103ea4cc);
        TupleType objectType = top->type;
        AppendListCall(stack, top);
        if (stack->postlist)
            RdrEmitPostList(&stack, node);
        RdrTupStackPush(&stack, RdrRegenTupVal(stack));
        Tuple *left;
        RdrTopStackMerge(&stack, &left, &right, 0);
        RdrAddCvts(&right, objectType, &stack->tail);
        AppendListCall(stack, left);
        RdrExtract(stack, tableType, 0, 0, tableAlign);
        RdrBinaryOp(&stack, OP_ADD, 0);
        RdrExtract(stack, functionType, 0, 0, align);
        callee = RdrTopStackDst(stack, 0, g_103ea4cc);
        callee->operandFlags |= 0x200;
        stack->tail = Tuple::MakeTmpUnary(OP_ARGUMENT, right->type, right, Tuple::InsertListAfter, stack->tail);
        object = stack->tail->dst;
        break;
    }
    default:
        __assume(0);
    }

    unsigned short intrinsic;
    if (node->op == P1_INTRIN)
        intrinsic = callee->number;
    else
        intrinsic = 0;
    int size;                                           // of the result
    if (node->type.IsBlock()) {
        size = node->size;
        State()->blockSize = size;
    } else {
        size = node->type.ShortSize();
    }

    CallTuple *call;
    Tuple *dst;                                         // where the result goes
    if (node->op != P1_INTRIN) {
        ReaderState *state = State();
        tagSYMBOL *symbol = 0;
        state->field_11580 = 0;
        if (callee->kind == KIND_SYMBOL) {
            symbol = callee->symbol;
            if ((state->module->flags_396 & 1) || state->field_dd30) {
                if (!(state->func->flags_e4_b & 4) && symbol->name && strcmp(symbol->name, "_CRT_INIT") == 0)
                    state->func->flags_e4 |= 4;
            }
            if ((symbol->flags & 0x400) && !DeferredDiagnosticPragma.value)
                state->flags_12418 |= 0x4000;
            if (symbol->flags & 0x200000) {
                unsigned char conv = node->convention;
                if (conv & 3) {
                    calleeChecked = 0;
                    node->convention = conv & ~3;
                } else {
                    switch (MetadataKindOf(symbol->metadata)) {
                    case 0:
                    case 2: {
                        // The callee's address goes through intrinsic 0xbb0.
                        Tuple *t = Tuple::MakeIntrinsic(OP_INTRINSIC, callee->type, Tuple::MakeTmpVar(callee->type), callee, 0, 0,
                                                        0, 0xbb0, Tuple::InsertListAfter, stack->tail);
                        t->dst->sym->definition = t;
                        stack->tail = t;
                        callee = t->dst;
                        calleeChecked = 1;
                        break;
                    }
                    default:
                        calleeChecked = 0;
                        break;
                    }
                }
            }
        }

        if (type == g_103ea4b8) {
            call = MakeCall<false>(OP_CALL, type, 0, callee, node->convention, Tuple::InsertListAfter, stack->tail);
            dst = 0;
            isVoid = 1;
            stack->tail = call;
        } else {
            // A block that does not fit a register comes back through a pointer.
            if (type.IsBlock() && !IsRegisterSize(size) && !state->managed)
                type = g_103ea4b0;
            if (!symbol)
                symbol = IndirectSymbol(callee);
            if ((symbol && IsNoReturn<false>(symbol) && !HasPendingCopy(stack)) ||
                (state->managed && type.IsBlock() && type.BaseType() != TY_VECTOR)) {
                dst = Tuple::MakeTmpVar(type);
                if (state->managed && type.IsBlock() && !dst->sym->size && size)
                    dst->sym->size = size;
                dst->sym->flags_b |= 6;
                if (managedPointer)
                    Tuple::MarkAsManagedPtrType(dst);
                call = (CallTuple *)Tuple::MakeCall(OP_CALL, type, dst, callee, node->convention, Tuple::InsertListAfter,
                                                    stack->tail);
                stack->tail = call;
            } else {
                call = MakeTmpCall(type, callee, node->convention, Tuple::InsertListAfter, stack->tail);
                stack->tail = call;
                dst = call->dst;
            }
        }

        if (!(func->flags_e4 & 0x100)) {
            tagSYMBOL *target;
            if (!(KindOf(call->src) == KIND_SYMBOL && (target = Tuple::GetCallFeSym(call)) && IsFunctionSym(target) && HasFunctionBit15(target) &&
                  !target->Bit(10) && target->Bit(21)))
                func->flags_e4 |= 0x100;
        }
        call->calleeChecked = calleeChecked;
        if (funcKind == RFT_VIRTUAL)
            call->isVirtual = 1;
        if (ECGBuilt.value || (TypeSystem::builder.value && TypeSystem::builder.value->field_0)) {
            tagCALLGRAPHNODE *caller = func->symbol->node;
            if (caller && funcKind == RFT_VIRTUAL) {
                // Virtual calls are numbered, and noted for the next pass with the object's type.
                unsigned short site;
                if (WpaBUPass.value)
                    site = caller->callSites++;
                else
                    site = state->callSites++;
                call->callSite = site;
                if (WpaBUPass.value && !(caller->flags_b3 & 2))
                    ECGAddVirtualCallSite(caller, devirtType, devirtOffset, devirtSym, site);
            }
        }
    } else {
        if (intrinsic >= 0xb92)
            fatal(0x25a);
        Tuple::Free(callee);
        if (type == g_103ea4b8) {
            call = (CallTuple *)Tuple::MakeIntrinsic(OP_INTRINSIC, type, 0, 0, 0, 0, 0, intrinsic, Tuple::InsertListAfter,
                                                     stack->tail);
            stack->tail = call;
            dst = 0;
            isVoid = 1;
        } else {
            TupleType resultType;
            resultType.bits = MscGetIntrinReturnType(intrinsic).bits;
            if (!resultType.bits)
                resultType = type;
            call = (CallTuple *)MakeTmpIntrinsic(resultType, intrinsic, Tuple::InsertListAfter, stack->tail);
            stack->tail = call;
            if (MdmHoistIntrinsicCalls(intrinsic) && (intrinsic == 0xde || intrinsic == 0xdf)) {
                // A block copy goes into a variable.
                if (resultType.Size())
                    dst = Tuple::MakeUserVar(newnametab(State()->func->symtab, 6, resultType.Size(), 1, MP_HEAP, 4, 0, 0));
                else
                    dst = Tuple::MakeUserVar(newnametab(State()->func->symtab, 6, node->size, 1, MP_HEAP, 4, 0, 0));
                Tuple::ReplaceDst(stack->tail, stack->tail->dst, dst);
            }
        }
        if (InDPStubProcessing() && IsDPWrappedIntrinsic(stack->tail))
            stack->tail->line = 0;
    }

    if (object)
        AppendSrc<0>(stack->tail, object);

    // The arguments.
    Tuple *block = MakeBlock();
    tagTUPSTACK *args = 0;
    RdrGetTuples(ilmap, func, &args, block, nest, 0);
    ReaderState *state = State();
    if (DebugCallSiteInfo.value && !state->managed && (state->module->flags_394 & 0x1000) && node->op == P1_CALL_BD) {
        if (KindOf(call->src) == KIND_SYMBOL) {
            call->field_43_0 = 0;
            call->siteType = 0;
        } else {
            call->field_43_0 = 0;
            call->siteType = node->id;
        }
    }
    if (call->opcode == OP_INTRINSIC && (Intrin_attrs[call->intrinsic].flags_10 & 0x20))
        args = RdrRevArgs(args);
    if (call->opcode == OP_CALL && devirtSym)
        CopyAttributesDevirt(call, devirtSym);
    Tuple::Free(block);

    if (args) {
        // The last argument can be an intrinsic that names the function to call.
        tagSYMBOL *helper = 0;
        Tuple *last = args->tail->src;
        if (HasDefinition(last) && KindOf(DefinitionOf(last->sym)) == KIND_INTRINSIC &&
            (IntrinsicOf(DefinitionOf(last->sym)) == 0x216 || IntrinsicOf(DefinitionOf(last->sym)) == 0x217 ||
             IntrinsicOf(DefinitionOf(last->sym)) == 0x220)) {
            Tuple *function = DefinitionOf(DefinitionOf(last->sym)->src->sym)->src;
            if (HasDefinition(function))
                function = function->sym->definition->src;
            helper = function->symbol;
            if (function->kind == KIND_VAR)
                helper = function->sym->symbol;
            RdrTupStackPop(&args);
        }
        if (call->kind == KIND_CALL) {
            call->helper = helper;
        } else {
            call->helper = helper;
            if (!(state->module->flags_398 & 1) && helper && state->funcSymbol->Bit(20) && call->kind == KIND_INTRINSIC &&
                NeedsFunction(intrinsic))
                helper->flags_36 |= 2;
            if (call->kind == KIND_INTRINSIC && intrinsic == 0x21b && state->managed)
                RdrFixLdObjArgs(args);
        }
    }
    if (args) {
        AppendSrc<1>(call, args->tail->dst);
        if (call->kind == KIND_CALL && !ConventionOf(call) && UntypedOf(args->tail))
            call->convention = 0x1c;
        while (args->next) {
            Tuple *value, *top;
            MergeTop<0>(&args, &value, &top, 0);
            if (call->get_kind() == KIND_CALL && !ConventionOf(call) && UntypedOf(value->sym->definition))
                call->convention = 0x1c;
            AppendSrc<1>(call, value);
        }
        tagTUPSTACK *post = args->postlist;
        if (post) {
            if (call->kind == KIND_CALL && !state->managed && !(func->flags_e4 & 0x4800000))
                post = FirstMustRunPost(post);
            if (post)
                RdrAppendPostList(args);
        }
        // The arguments' code goes before the call's.
        args->next = stack->next;
        stack->next = args;
        MergeTop<1>(&stack, 0, 0, 1);
    }
    if (node->type.IsBlock())
        state->blockSize = size;

    // A result that is computed out of line goes into a variable.
    if (KindOf(call) == KIND_INTRINSIC && call->dst && MscHoistIntrinTuple(call) && intrinsic != 0xde && intrinsic != 0xdf) {
        dst = Tuple::MakeTmpVar(call->dst->type);
        dst->sym->flags_b |= 6;
        if (managedPointer)
            Tuple::MarkAsManagedPtrType(dst);
        Tuple::ReplaceDst(call, call->dst, dst);
    }
    int hoist;
    if ((call->kind == KIND_CALL && state->managed && node->type.IsNonVectorBlock()) ||
        (call->kind == KIND_INTRINSIC && MscHoistIntrinTuple(call)))
        hoist = 1;
    else
        hoist = 0;

    if (call->opcode == OP_INTRINSIC) {
        if (IntrinsicOf(call) == 0xdf) {
            RdrProcessMbArg(stack, func);
        } else {
            call = (CallTuple *)MscProcessIntrinsic(func, call);
            stack->tail = call;
            if (intrinsic == 0x73a || intrinsic == 0x73b || intrinsic == 0x739 || intrinsic == 0x736 || intrinsic == 0x737 ||
                intrinsic == 0x738) {
                if ((call->flags & 1) && call->opcode == OP_ASSIGN && HasDefinition(call->dst)) {
                    stack->tail = call->prev;
                    AppendListCall(stack, Tuple::Copy(call->src, MP_HEAP));
                    Tuple::Unlink(call);
                }
            }
            if (call->opcode == OP_BLOCK_ASSIGN)
                RdrHoistMbAssign(&stack);
        }
        if (intrinsic == 0x151 || intrinsic == 0x152 || intrinsic == 0x223) {
            // A throw: nothing after it runs.
            RdrTupStackPush(&stack->postlist, Tuple::MakeBranch(OP_EXIT, 0, State()->exitLabel, 0, 0, 0, 0));
            State()->exitUsed = 1;
        }
    } else {
        tagSYMBOL *symbol = GetCallFeSym(call->src);
        if (symbol && IsNoReturn<true>(symbol) && (!dst || (IsKind(dst, 6) && dst->sym->kind == 3 && !dst->sym->definition))) {
            Tuple *jump = Tuple::MakeBranch(OP_EXIT, 0, State()->exitLabel, 0, 0, Tuple::InsertListAfter, stack->tail);
            stack->tail = jump;
            call->exit = jump;
            hoist = 1;
            State()->exitUsed = 1;
        }
        unsigned convention = node->convention & 0x1c;
        int calleePops;                                 // invented and never read: without it c2 drops the switch, which the
                                                        // original keeps although all its arms do the same
        switch (convention) {
        case 0:
            calleePops = 0;
            break;
        case 4: case 8: case 0xc: case 0x10: case 0x14: case 0x18:
            calleePops = 1;
            break;
        default:
            __assume(0);
        }
        int needStrParam = 0;
        int baseType = (int)node->type.BaseType();
        if (baseType >= TY_FLOAT) {
            switch (baseType) {
            case TY_FLOAT:
                if (convention == 8)
                    needStrParam = 1;
                break;
            case TY_STRUCT:
                if (!IsRegisterSize((unsigned)size) && !state->managed)
                    needStrParam = 1;
                break;
            case TY_VECTOR:
                calleePops = 2; break;                  // keeps case 7 past SwTidyCases so SwMdLowerSubSwitch emits the dead dec eax; jmp
            }
        }
        if (needStrParam) {
            dst = RdrStrParam(func, call, size, node);
            if (!call->exit)
                stack->tail = dst;
        }
        call->hasCopiedArgument = HasCopiedArgument(call);
    }

    if (popState) {
        // The state ends behind the call unless its arguments ended it.
        int count = 0;
        for (tagTUPSTACK *s = stack->prelist; s; s = s->next) {
            int pushed;
            if (RdrProcessPushState(s->tail, &pushed, func) && pushed)
                count++;
        }
        popState = fix_function_popstate_early_ivmbarg(popState, call->prev, 0, count, func);
        if (popState) {
            Tuple *tmp = Tuple::MakeTmpReg(popState->type);
            SymSetSyDef(tmp->sym, popState);
            Tuple::AppendDst(popState, tmp);
            Tuple::InsertBeforeSrc(call, call->src->next, tmp);
            Tuple::InsertListAfter(call->prev, popState, 0);
        }
    }

    // What stands on the stack for the call.
    if (hoist) {
        RdrHoistTupStack(stack);
        if (!isVoid) {
            if (!dst) {
                dst = Tuple::MakeTmpVar(g_103ea4bc);
                if (managedPointer)
                    Tuple::MarkAsManagedPtrType(dst);
            }
            tagSYM *sym = dst->kind == KIND_INDIR ? dst->src->sym : dst->sym;
            sym->flags_b |= 6;
            Tuple *copy = Tuple::Copy(dst, MP_HEAP); Tuple::InsertListAfter(stack->head, copy, 0); // local keeps push 0 after Copy
            stack->tail = stack->head->next;
        }
    }
    if (isVoid)
        AppendList(stack, MakeIntConst(g_103ea4bc, 0));
    if (managedPointer) {
        if (call->kind == KIND_CALL)
            Tuple::MarkAsManagedPtrType(call);
        else if (call->kind == KIND_INTRINSIC)
            Tuple::MarkAsManagedPtrType(call);
    }
    if (funcKind == RFT_THUNK) {
        Tuple *function = Tuple::MakeUserVar(funcSym);
        TupleType functionType = function->type;
        function = Tuple::MakeTmpUnary(OP_ARGUMENT, functionType, function, Tuple::InsertBefore, call)->dst;
        function = Tuple::MakeTmpIntrinsic(OP_INTRINSIC, functionType, function, 0, 0, 0, 0xbb5, Tuple::InsertBefore, call)->dst;
        Tuple::AppendSrc(call, function);
    }
    *pstack = stack;
}
