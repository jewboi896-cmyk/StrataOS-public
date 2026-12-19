#pragma once

// General Rule: Anything that has P prefixed onto it represents a pointer, U represents the unsigned version of the type,
// and I or S represents the signed version of the type

// Provides the primitive definitions
#include <stdint.h>

#include <uchar.h>

// compiler version check - requires C23 or later
#if !defined(__STDC_VERSION__) || __STDC_VERSION__ < 202311L
#error "StrataOS requires C23 or later to be installed on the target machine"
#endif

// Core and Null Definitions
typedef void Void;
typedef void* Pvoid;

typedef typeof(nullptr) Nptr;
// A typedef for a non-null pointer, C doesnt have a built in type so actual enforcement needs to come through methods and runtime checks
typedef void* Nnptr;
// typedef for an optional null pointer. again C doesnt have a built in type so its aliased as a void pointer
typedef void* Optnptr;

// boolean definition
typedef uint8_t Bool;
typedef uint8_t* Pbool;
#define TRUE 1
#define FALSE 0

// Fixed Width Integer Types
typedef uint8_t U8;
typedef uint8_t* Pu8;
typedef int8_t I8;
typedef int8_t* Pi8;

typedef uint16_t U16;
typedef uint16_t* Pu16;
typedef int16_t I16;
typedef int16_t* Pi16;

typedef uint32_t U32;
typedef uint32_t* Pu32;
typedef int32_t I32;
typedef int32_t* Pi32;

typedef uint64_t U64;
typedef uint64_t* Pu64;
typedef int64_t I64;
typedef int64_t* Pi64;

// Byte and Character Types
typedef uint8_t Byte;
typedef uint8_t* Pbyte;
typedef uint8_t Ubyte;
typedef uint8_t* Pubyte;
typedef int8_t Sbyte;
typedef int8_t* Psbyte;

typedef char Char;
typedef char* Pchar;
typedef signed char Schar;
typedef signed char* Pschar;
typedef unsigned char Uchar;
typedef unsigned char* Puchar;

// Standard Integer Aliases
typedef int16_t Short;
typedef int16_t* Pshort;
typedef int16_t Sshort;
typedef int16_t* Psshort;
typedef uint16_t Ushort;
typedef uint16_t* Pushort;

typedef int64_t Long;
typedef int64_t* Plong;
typedef int64_t Slong;
typedef int64_t* Pslong;
typedef uint64_t Ulong;
typedef uint64_t* Pulong;
typedef int64_t Llong;
typedef int64_t* Pllong;
typedef int64_t Sllong;
typedef int64_t* Psllong;
typedef uint64_t Ullong;
typedef uint64_t* Pullong;

// Floating Point Definitions
// These should not be used inside of the core of the kernel as they use FPU/SSE/AVX registers which are usually
// not saved during a context switch
#ifndef STRATA_KERNEL_CORE_TYPES
  typedef float Float; // 4 bytes
  typedef float* Pfloat;
  typedef double Double; // 8 bytes
  typedef double* Pdouble;

  // avoid using Ldouble across FFI boundaries between C and the other languages used in this OS
  typedef long double Ldouble; // 16 bytes
  typedef long double* Pldouble;
#endif

// Memory, Address & Size Types - All 8 bytes
typedef uint64_t Size;
typedef uint64_t* Psize;
typedef int64_t Ssize;
typedef int64_t* Pssize;
typedef uintptr_t Uptr;
typedef uintptr_t* Puptr;
typedef intptr_t Iptr;
typedef intptr_t* Piptr;

// C String aliases because C dosent have a built in String class like C++ or Java.
// C treats Strings as arrays of characters so that is what i will do
// This also makes the FFI easier between C and the other languages in this OS
typedef char* Nstr; // narrow
typedef char** Pnstr;
// Note: char8_t isnt the same as Rust's u8* so cast at the border if/when needed
typedef char8_t* U8str;
typedef char8_t** Pu8str;
typedef const char8_t* Cu8str;
typedef const char8_t** Pcu8str;
typedef const char* Cnstr; // const narrow
typedef const char** Pcnstr;
typedef char16_t* Wstr; // wide
typedef char16_t** Pwstr;
typedef const char16_t* Cwstr; // const wide
typedef const char16_t** Pcwstr;

// Handle definition. Im borrowing from the Windows API that uses opaque pointers to files as a void pointer named Handle
typedef Pvoid Handle;
typedef Handle* Phandle;

#define INVALID_HANDLE ((Handle)(Iptr)(-1))
static inline Bool isValidHandle(const Handle handle) { return handle != Nptr && handle != INVALID_HANDLE; }

#define STRATA_DECLARE_HANDLE(name) typedef struct name##__ *name, **P##name

// Define each handle
STRATA_DECLARE_HANDLE(HProcess); // Handle to a process
STRATA_DECLARE_HANDLE(HThread); // Handle to a thread
STRATA_DECLARE_HANDLE(HFile); // Handle to a file
STRATA_DECLARE_HANDLE(HDirectory); // Handle to a directory
STRATA_DECLARE_HANDLE(HDevice); // Handle to a device
STRATA_DECLARE_HANDLE(HSocket); // Handle to a network socket
STRATA_DECLARE_HANDLE(HEvent); // Handle to an event
STRATA_DECLARE_HANDLE(HMutex); // Handle to a mutex
STRATA_DECLARE_HANDLE(HVirtMemObj); // Handle to a virtual memory object
STRATA_DECLARE_HANDLE(HMemSection); // Handle to a memory section for creating shared memory buffers for zero cost IPC
STRATA_DECLARE_HANDLE(HVirtAddSpace); // Handle to a virtual address space
STRATA_DECLARE_HANDLE(HDriverMod); // Handle to a driver module
STRATA_DECLARE_HANDLE(HLibraryMod); // Handle to a library module
STRATA_DECLARE_HANDLE(HSemaphore); // Handle to a semaphore (manages resource pools)
STRATA_DECLARE_HANDLE(HReadWriteLock); // Handle to a Read-Write Lock
STRATA_DECLARE_HANDLE(HTimer); // Handle to a timer

STRATA_DECLARE_HANDLE(HPipe); // Handle to a pipe for IPC (Unidirectional byte stream)
STRATA_DECLARE_HANDLE(HChannel); // Handle to a channel for IPC (bidirectional message-passing endpoint)
STRATA_DECLARE_HANDLE(HPort); // Handle to a general I/O port
STRATA_DECLARE_HANDLE(HIoCompletionPort); // Handle to a completion port
STRATA_DECLARE_HANDLE(HEventQueue); // Handle to a event polling queue
STRATA_DECLARE_HANDLE(HJob); // Handle to a general job (used for tracking resource quotas, CPU limits, or killing process trees cleanly)

STRATA_DECLARE_HANDLE(HInterrupt); // Handle to a general CPU interrupt
STRATA_DECLARE_HANDLE(HDirectMemAccessBuff); // Handle to a direct memory access buffer
STRATA_DECLARE_HANDLE(HToken); // Handle to a token for security and stuff
// more will probably be added later/eventually

// Define Status return codes - Bit Packed Signed 32 bit integers
typedef I32 Status;
typedef I32* Pstatus;

// Status return codes
// Layout: 2 severity bits, 6 subsystem bits, and 24 code bits
// The result is stored as a signed 32-bit integer
#define STATUS_SEVERITY_SUCCESS 0x0U
#define STATUS_SEVERITY_INFO 0x1U
#define STATUS_SEVERITY_WARNING 0x2U
#define STATUS_SEVERITY_ERROR 0x3U
#define STRATA_CORE 0x00U
#define STRATA_MMU 0x01U
#define STRATA_SCHED 0x02U
#define STRATA_IPC 0x03U
#define STRATA_FILESYS 0x04U
#define STRATA_DRIVER 0x05U
#define STRATA_NETWORK 0x06U
#define STRATA_SYSTEM 0x07U
#define STRATA_SECURITY 0x08U
#define STRATA_LOADER 0x09U /* lib and driver modules */
#define STRATA_INTERRUPT 0x0AU
#define STRATA_TIMER 0x0BU
#define STRATA_IO 0x0CU

static inline Status makeStatus(const U32 severity, const U32 statusLevel, const U32 code) {
  const U32 value = ((severity & 0x3U) << 30U) | ((statusLevel & 0x3FU) << 24U) | (code & 0xFFFFFFU);
  return (Status) value;
}

// Right now, warnings are treated the same as errors. this may change in the future
static inline Bool statusOk(const Status status) { return status >= 0; }
static inline Bool statusFailed(const Status status) { return status < 0; }
static inline U32 statusSeverity(const Status status) { return ((U32) status >> 30U) & 0x3U;}
static inline U32 statusStrata(const Status status) { return ((U32) status >> 24U) & 0x3FU; }
static inline U32 statusCode(const Status status) { return (U32) status & 0xFFFFFFU; }

// Define all of the different statuses that could occur
#define STATUS_SUCCESS makeStatus(STATUS_SEVERITY_SUCCESS, STRATA_CORE, 0x000000)
#define STATUS_PENDING makeStatus(STATUS_SEVERITY_INFO, STRATA_CORE, 0x000001)
#define STATUS_GENERIC_ERROR makeStatus(STATUS_SEVERITY_ERROR, STRATA_CORE, 0x000001)
#define STATUS_INVALID_PARAMETER_ERROR makeStatus(STATUS_SEVERITY_ERROR, STRATA_CORE, 0x000002)
#define STATUS_OUT_OF_MEMORY_ERROR makeStatus(STATUS_SEVERITY_ERROR, STRATA_MMU, 0x000001)
#define STATUS_ACCESS_DENIED_ERROR makeStatus(STATUS_SEVERITY_ERROR, STRATA_CORE, 0x000003)
#define STATUS_NOT_FOUND_ERROR makeStatus(STATUS_SEVERITY_ERROR, STRATA_CORE, 0x000004)
#define STATUS_ALREADY_EXISTS_ERROR makeStatus(STATUS_SEVERITY_ERROR, STRATA_CORE, 0x000005)
#define STATUS_INVALID_HANDLE_ERROR makeStatus(STATUS_SEVERITY_ERROR, STRATA_CORE, 0x000006)
#define STATUS_NOT_IMPLEMENTED_ERROR makeStatus(STATUS_SEVERITY_ERROR, STRATA_SYSTEM, 0x000001)
#define STATUS_TIMEOUT_ERROR makeStatus(STATUS_SEVERITY_ERROR, STRATA_SCHED, 0x000001)
#define STATUS_BUFFER_TOO_SMALL_ERROR makeStatus(STATUS_SEVERITY_ERROR, STRATA_CORE, 0x000007)
#define STATUS_IO_FAILURE_ERROR makeStatus(STATUS_SEVERITY_ERROR, STRATA_DRIVER, 0x000001)
#define STATUS_BAD_IMAGE_ERROR makeStatus(STATUS_SEVERITY_ERROR, STRATA_LOADER, 0x000001)
// more will probably be added later/eventually

// Compile time architecture checks so that as much can fail at compile time rather then runtime
static_assert(sizeof(Pvoid) == 8, "64-bit architecture required");
static_assert(sizeof(Long) == 8, "Long must be 8 bytes on a 64 bit target architecture");
static_assert(sizeof(Bool) == 1, "Bool must be 1 byte on a 64 bit target architecture");
static_assert(sizeof(Handle) == 8, "Handle must be 8 bytes");
static_assert(sizeof(HFile) == 8, "Opaque handle must be 8 bytes");
static_assert(sizeof(Status) == 4, "Status must be 4 bytes");
