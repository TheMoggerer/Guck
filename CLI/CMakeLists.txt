add_executable(GuckCLI
	"Source/main.c"
)

target_link_libraries(GuckCLI PRIVATE GuckCompiler)