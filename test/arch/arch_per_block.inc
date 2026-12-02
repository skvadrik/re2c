supported_archs = ["x86"];
arch_dependent_vectorization = 1;

code:yyskip =
    topindent (.api.generic
        ? YYSKIP (.api_style.functions ? "();")
        : "++" YYCURSOR ";"
    ) (.x86 ? " /* skip: x86 */" : " /* skip: none */") nl;
