%{
#include "parser.tab.h"
%}

%%

[a-zA-Z][a-zA-Z0-9]*    { return IDENTIFIER; }
[^a-zA-Z0-9\n]+         { return INVALID; }
\n                      { return 0; }  // End input on newline
.                       { return INVALID; }

%%

int yywrap() {
    return 1;
}

