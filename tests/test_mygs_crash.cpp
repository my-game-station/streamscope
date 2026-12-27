#include "../src/mygs_crash.hpp"

#include <cassert>
#include <cstdlib>
#include <cstdio>
#include <string>

#include <sys/mman.h>
#include <sys/resource.h>
#include <sys/wait.h>

// What a child that dies in `crash` writes to stderr. It must die of the signal itself.
static std::string report( int nSignal, void ( *crash )() )
{
	int fds[2];
	assert( pipe( fds ) == 0 );
	pid_t pid = fork();
	if ( pid == 0 )
	{
		rlimit none = {};
		setrlimit( RLIMIT_CORE, &none );
		dup2( fds[1], STDERR_FILENO );
		mygs_crash::install();
		crash();
		_exit( 0 );
	}
	close( fds[1] );
	std::string out;
	char buffer[4096];
	for ( ssize_t n; ( n = read( fds[0], buffer, sizeof( buffer ) ) ) > 0; )
		out.append( buffer, n );
	close( fds[0] );
	int status = 0;
	assert( waitpid( pid, &status, 0 ) == pid );
	fputs( out.c_str(), stdout );
	assert( WIFSIGNALED( status ) && WTERMSIG( status ) == nSignal );
	return out;
}

int main()
{
	std::string head = "streamscope: fatal signal 11 in ";
	std::string bad = report( SIGSEGV, [] { *(volatile int *) nullptr = 1; } );
	assert( bad.starts_with( head ) && bad.find( "test" ) != std::string::npos );

	// A library that was unloaded: the unwinder itself faults on the address.
	std::string gone = report( SIGSEGV, []
	{
		void *page = mmap( nullptr, 4096, PROT_READ | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0 );
		munmap( page, 4096 );
		reinterpret_cast<void ( * )()>( page )();
		asm volatile( "" );
	} );
	assert( gone.starts_with( head ) );
	assert( gone.find( "mygs_crash_test(" ) != std::string::npos ); // the caller

	assert( report( SIGABRT, [] { abort(); } ).starts_with( "streamscope: fatal signal 06 in " ) );
}
