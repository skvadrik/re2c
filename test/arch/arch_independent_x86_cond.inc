supported_archs = [];
arch_dependent_vectorization = 0;

code:yyskip =
    topindent (.api.generic
        ? YYSKIP (.api_style.functions ? "();")
        : "++" YYCURSOR ";"
    ) (.x86 ? " /* skip: x86 */" : " /* skip: none */") nl;
