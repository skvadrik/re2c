supported_archs = ["x86"];
arch_dependent_vectorization = 1;

code:yyskip = topindent (.x86 ? YYCURSOR " += 1 // skip: x86" : YYCURSOR " += 1 // skip: none") nl;
