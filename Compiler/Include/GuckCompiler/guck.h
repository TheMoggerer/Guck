#include "../../Header/codegen.h"
#include "../../Header/lexer.h"
#include "../../Header/token.h"
#include "../../Header/str.h"
#include "../../Header/arena.h"
#include "../../Header/vector.h"

#ifdef REMOVE_GUCK_NAMESPACE

#define String Guck_String
#define String_Convert Guck_String_Convert
#define String_AppendChar Guck_String_AppendChar
#define String_AppendCString Guck_String_AppendCString
#define String_AppendString Guck_String_AppendString
#define String_Free Guck_String_Free
#define String_Copy Guck_String_Copy
#define String_AppendArenaString Guck_String_AppendArenaString

#define ArenaString Guck_ArenaString
#define ArenaString_Convert Guck_ArenaString_Convert
#define ArenaString_AppendChar Guck_ArenaString_AppendChar
#define ArenaString_AppendCString Guck_ArenaString_AppendCString
#define ArenaString_AppendString Guck_ArenaString_AppendString
#define ArenaString_AppendArenaString Guck_ArenaString_AppendArenaString
#define ArenaString_Copy Guck_ArenaString_Copy

#define StringView Guck_StringView
#define StringView_RefString Guck_StringView_RefString
#define StringView_RefArenaString Guck_StringView_RefArenaString
#define StringView_Compare Guck_StringView_Compare
#define StringView_RefCString Guck_StringView_RefCString

#define Token Guck_Token
#define TokenVector Guck_TokenVector
#define TokenVector_Init Guck_TokenVector_Init
#define TokenVector_Append Guck_TokenVector_Append
#define TokenVector_Free Guck_TokenVector_Free

#define Lexer Guck_Lexer
#define Lexer_Peek Guck_Lexer_Peek
#define Lexer_PeekAhead Guck_Lexer_PeekAhead
#define Lexer_Advance Guck_Lexer_Advance
#define Lexer_GetNextToken Guck_Lexer_GetNextToken
#define Lexer_GetKeyword Guck_Lexer_GetKeyword
#define Lexer_GetNum Guck_Lexer_GetNum
#define Lexer_GetString Guck_Lexer_GetString
#define Lexer_IsWhitespace Guck_Lexer_IsWhitespace
#define Lexer_GetSymbol Guck_Lexer_GetSymbol

#define Arena Guck_Arena
#define Arena_Init Guck_Arena_Init
#define Arena_Alloc Guck_Arena_Alloc
#define Arena_Free Guck_Arena_Free
#define Arena_FreeLast Guck_Arena_FreeLast
#define Arena_Bump Guck_Arena_Bump

#define Vector Guck_Vector
#define Vector_Init Guck_Vector_Init
#define Vector_PushBack Guck_Vector_PushBack
#define Vector_Pop Guck_Vector_Pop
#define Vector_Free Guck_Vector_Free

#define ArenaVector Guck_ArenaVector
#define ArenaVector_Init Guck_ArenaVector_Init
#define ArenaVector_PushBack Guck_ArenaVector_PushBack
#define ArenaVector_Pop Guck_ArenaVector_Pop

#endif