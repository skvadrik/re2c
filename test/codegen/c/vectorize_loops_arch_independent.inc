supported_archs = [];
supported_features = ["nested-ifs", "bitmaps", "computed-gotos", "case-ranges",
    "tags", "captures", "captvars", "vectorize-loops"];

arch_dependent_vectorization = 0;

code:bool_not = "not (" lhs ")";
code:break = topindent "LEAVE_LOOP;" nl;
code:yyshift =
    topindent (.backward ? "RETREAT(" : "ADVANCE(") YYCURSOR ", " offset ");" nl;

code:type_vec16 = "VEC16_T";
code:type_vec32 = "VEC32_T";
code:type_vec16_mask = "VEC16_MASK_T";
code:type_vec32_mask = "VEC32_MASK_T";

code:yypeek16 = (.api.generic
    ? YYPEEK16 (.api_style.functions ? "()")
    : "VEC16_LOAD(" YYCURSOR ")");
code:yypeek32 = (.api.generic
    ? YYPEEK32 (.api_style.functions ? "()")
    : "VEC32_LOAD(" YYCURSOR ")");
code:vec16_splat = (.x86 ? "X86_ONLY" : "GENERIC") "_VEC16_SPLAT(" val ")";
code:vec32_splat = (.x86 ? "X86_ONLY" : "GENERIC") "_VEC32_SPLAT(" val ")";
code:vec16_sub = "VEC16_SUB(" lhs ", " rhs ")";
code:vec32_sub = "VEC32_SUB(" lhs ", " rhs ")";
code:vec16_cmpeq = "VEC16_CMPEQ(" lhs ", " rhs ")";
code:vec32_cmpeq = "VEC32_CMPEQ(" lhs ", " rhs ")";
code:vec16_cmpgt = "VEC16_CMPGT(" lhs ", " rhs ")";
code:vec32_cmpgt = "VEC32_CMPGT(" lhs ", " rhs ")";
code:vec16_or = "VEC16_OR(" lhs ", " rhs ")";
code:vec32_or = "VEC32_OR(" lhs ", " rhs ")";
code:vec16_movemask = "VEC16_MOVEMASK(" lhs ")";
code:vec32_movemask = "VEC32_MOVEMASK(" lhs ")";
code:vec16_ctz = "VEC16_CTZ(" lhs ")";
code:vec32_ctz = "VEC32_CTZ(" lhs ")";
code:vec16_cleanup = "";
code:vec32_cleanup = "";
