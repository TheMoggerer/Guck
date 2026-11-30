#include "../../Header/codegen.h"
#include "../../Header/lexer.h"
#include "../../Header/token.h"
#include "../../Header/str.h"

#ifdef REMOVE_GUCK_NAMESPACE

#define String Guck_String
#define String_Convert Guck_String_Convert
#define String_AppendChar Guck_String_AppendChar
#define String_AppendCString Guck_String_AppendCString
#define String_AppendString Guck_String_AppendString
#define String_Free Guck_String_Free

#define Token Guck_Token
#define TokenVector Guck_TokenVector
#define TokenVector_Init Guck_TokenVector_Init
#define TokenVector_Append Guck_TokenVector_Append
#define TokenVector_Free Guck_TokenVector_Free

#define Lexer Guck_Lexer
#define Lexer_Peek Guck_Lexer_Peek
#define Lexer_Advance Guck_Lexer_Advance

#endif