add_library(GuckCompiler
	"Source/codegen.c"
	"Source/lexer.c"
	"Source/token.c"
    "Source/str.c"
    "Source/arena.c"
    "Source/vector.c"
)

target_include_directories(GuckCompiler
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/Include"
)

set_target_properties(GuckCompiler PROPERTIES
    VERSION 1.0.0
    SOVERSION 1
)