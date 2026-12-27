#pragma once

#include <csetjmp>
#include <csignal>
#include <cstdint>
#include <cstring>
#include <initializer_list>

#include <execinfo.h>
#include <pthread.h>
#include <ucontext.h>
#include <unistd.h>

// MyGS: MyGS's host runs with a hard core limit of 0 (it guards Steam credentials), so a crash
// leaves no core dump. Print the crashing thread and its stack to stderr (streamscope.log).
namespace mygs_crash
{
	inline thread_local sigjmp_buf t_Unwind;
	inline thread_local volatile sig_atomic_t t_bUnwinding = 0;

	inline void handler( int nSignal, siginfo_t *, void *pContext )
	{
		// Reading a broken stack can fault too: go on after it.
		if ( t_bUnwinding )
			siglongjmp( t_Unwind, 1 );

		char szName[16] = {};
		pthread_getname_np( pthread_self(), szName, sizeof( szName ) );
		const char szHead[] = "streamscope: fatal signal ";
		const char szSignal[] = { char( '0' + nSignal / 10 % 10 ), char( '0' + nSignal % 10 ), ' ', 'i', 'n', ' ' };
		(void) !write( STDERR_FILENO, szHead, sizeof( szHead ) - 1 );
		(void) !write( STDERR_FILENO, szSignal, sizeof( szSignal ) );
		(void) !write( STDERR_FILENO, szName, strlen( szName ) );
		(void) !write( STDERR_FILENO, "\n", 1 );

		void *pFrames[ 64 ];
		volatile int nTry = 0;
		t_bUnwinding = 1;
		sigsetjmp( t_Unwind, 1 );
		nTry = nTry + 1;
		if ( nTry == 1 )
			backtrace_symbols_fd( pFrames, backtrace( pFrames, 64 ), STDERR_FILENO );
#if defined(__x86_64__)
		else if ( nTry <= 3 )
		{
			// A call into code that is gone: where it went, then where it came from.
			const greg_t *pRegs = static_cast<ucontext_t *>( pContext )->uc_mcontext.gregs;
			pFrames[0] = nTry == 2 ? reinterpret_cast<void *>( pRegs[REG_RIP] ) : *reinterpret_cast<void **>( pRegs[REG_RSP] );
			backtrace_symbols_fd( pFrames, 1, STDERR_FILENO );
			if ( nTry == 2 )
				siglongjmp( t_Unwind, 1 );
		}
#endif
		t_bUnwinding = 0;

		signal( nSignal, SIG_DFL );
		raise( nSignal );
	}

	inline void install()
	{
		// backtrace() loads libgcc on its first call, which must not happen in the handler.
		void *pFrame = nullptr;
		backtrace( &pFrame, 1 );
		struct sigaction action = {};
		action.sa_sigaction = handler;
		action.sa_flags = SA_SIGINFO | SA_NODEFER;
		for ( int nSignal : { SIGSEGV, SIGBUS, SIGILL, SIGFPE, SIGABRT } )
			sigaction( nSignal, &action, nullptr );
	}
}
