#pragma once

// General Rule: Anything that has P prefixed onto it represents a pointer, U represents the unsigned version of the type,
// and I or S represents the signed version of the type

// Provides primitive definitions
#include <cstdint>

// for the non-null wrapper class
#include <cassert>

// for the optional null pointer
#include <optional>

// for the bit cast in the makeStatus method defined later in this file
#include <bit>

// for the nullptr_t
#include <cstddef>

// compiler version check
static_assert(__cplusplus >= 202002L, "StrataOS requires C++20 or later to be installed on the target machine.");

namespace strata::types {
   namespace core {
      // Core and Null Definitions
      using Void = void;
      using Pvoid = void*;
      using Nptr = std::nullptr_t;

      // class for a non-null pointer as C++ doesnt have a built-in type and i think it would be generally easier
      // to be able to distinguish explicitly these sorts of things
      template <typename T>
      class NonNull {
      private:
         T* ptr;
      public:
         explicit NonNull(T* pointer) noexcept : ptr(pointer) { assert(pointer != nullptr); }
         [[nodiscard]] T* getPtr() const noexcept { return ptr; }
      };

      using Nnptr = NonNull<void>;

      // never pass Optnptr directly across ABI, use a raw ptr with nullptr or a class wrapper that stores nullptr for the
      // empty case
      using Optnptr = std::optional<Nnptr>;
   }

   namespace boolean {
      // Boolean definition
      using Bool = std::uint8_t;
      using Pbool = Bool*;

      inline constexpr Bool TRUE = 1;
      inline constexpr Bool FALSE = 0;
   }

   namespace integers {
      // Fixed Width Integer Types
      using U8 = std::uint8_t;
      using Pu8 = U8*;
      using I8 = std::int8_t;
      using Pi8 = I8*;

      using U16 = std::uint16_t;
      using Pu16 = U16*;
      using I16 = std::int16_t;
      using Pi16 = I16*;

      using U32 = std::uint32_t;
      using Pu32 = U32*;
      using I32 = std::int32_t;
      using Pi32 = I32*;

      using U64 = std::uint64_t;
      using Pu64 = U64*;
      using I64 = std::int64_t;
      using Pi64 = I64*;
   }

   namespace bytes {
      // Byte Types
      using Byte = std::uint8_t;
      using Pbyte = Byte*;

      using Ubyte = std::uint8_t;
      using Pubyte = Ubyte*;

      using Sbyte = std::int8_t;
      using Psbyte = Sbyte*;

   }

   namespace characters {
      // Character Types
      using Char = char;
      using Pchar = Char*;

      using Schar = signed char;
      using Pschar = Schar*;

      using Uchar = unsigned char;
      using Puchar = Uchar*;
   }

   namespace shorts {
      using Short = std::int16_t;
      using Pshort = Short*;

      using Sshort = std::int16_t;
      using Psshort = Sshort*;

      using Ushort = std::uint16_t;
      using Pushort = Ushort*;
   }

   namespace longs {
      using Long = std::int64_t;
      using Plong = Long*;

      using Slong = std::int64_t;
      using Pslong = Slong*;

      using Ulong = std::uint64_t;
      using Pulong = Ulong*;

      using Llong = std::int64_t;
      using Pllong = Llong*;

      using Sllong = std::int64_t;
      using Psllong = Sllong*;

      using Ullong = std::uint64_t;
      using Pullong = Ullong*;
   }

   namespace floating_points {
      // Floating Point Definitions
      // These should not be used inside the kernel core because they may use
      // FPU/SSE/AVX registers, which are not necessarily saved during a context
      // switch.
      #ifndef STRATA_KERNEL_CORE_TYPES
        using Float = float;
        using Pfloat = Float*;

        using Double = double;
        using Pdouble = Double*;

        // Avoid using Ldouble across FFI boundaries between C and other OS languages
        using Ldouble = long double;
        using Pldouble = Ldouble*;
      #endif
   }

   namespace size {
      using Size = std::uint64_t;
      using Psize = Size*;

      using Ssize = std::int64_t;
      using Pssize = Ssize*;
   }

   namespace pointers {
      using Uptr = std::uintptr_t;
      using Puptr = Uptr*;

      using Iptr = std::intptr_t;
      using Piptr = Iptr*;
   }

   namespace strings {
      // String aliases
      // Represented as character pointers to preserve C ABI compatibility and the other languages used

      // Narrow strings
      using Nstr = char*;
      using Pnstr = Nstr*;

      using Cnstr = const char*;
      using Pcnstr = Cnstr*;

      // UTF-8 specific type defs
      using U8str = char8_t*;
      using Pu8str = U8str*;

      using Cu8str = const char8_t*;
      using Pcu8str = Cu8str*;

      // Wide strings (UTF-16)
      using Wstr = char16_t*;
      using Pwstr = Wstr*;

      using Cwstr = const char16_t*;
      using Pcwstr = Cwstr*;
   }

   namespace handles {
      // Generic Handle definition mirroring the Windows API naming conventions
      // Since generic HANDLEs are just opaque pointers, use the strongly typed handles when the type is known
      using Handle = core::Pvoid;
      using Phandle = Handle*;

      // The reserved invalid generic handle representation
      // The conversion is implementation defined so its intentionally not marked as constexpr
      // representation assumes the target architecture and ABI support the chosen invalid-handle convention
      inline Handle const INVALID_HANDLE = reinterpret_cast<Handle>(static_cast<pointers::Uptr>(~pointers::Uptr{0}));

      [[nodiscard]] inline bool isValidHandle(Handle handle) noexcept {
        return handle != nullptr && handle != INVALID_HANDLE;
      }

      // Declare distinct and intentionally incomplete struct type for each distinct handle category
      // This provides type safety without needing to construct a dummy object each time we need a new type
      #define STRATA_DECLARE_HANDLE(name) \
        struct name##__;                  \
        using name = name##__*;           \
        using P##name = name*

      // Typed Handles
      STRATA_DECLARE_HANDLE(HProcess); // Handle to a process
      STRATA_DECLARE_HANDLE(HThread); // Handle to a thread
      STRATA_DECLARE_HANDLE(HFile); // Handle to a file
      STRATA_DECLARE_HANDLE(HDirectory); // Handle to a directory
      STRATA_DECLARE_HANDLE(HDevice); // Handle to a device
      STRATA_DECLARE_HANDLE(HSocket); // Handle to a network socket
      STRATA_DECLARE_HANDLE(HEvent); // Handle to an event
      STRATA_DECLARE_HANDLE(HMutex); // Handle to a mutex
      STRATA_DECLARE_HANDLE(HVirtMemObj); // Handle to a virtual memory object
      STRATA_DECLARE_HANDLE(HMemSection); // Handle to a memory section for shared-memory IPC
      STRATA_DECLARE_HANDLE(HVirtAddSpace); // Handle to a virtual address space
      STRATA_DECLARE_HANDLE(HDriverMod); // Handle to a driver module
      STRATA_DECLARE_HANDLE(HLibraryMod); // Handle to a library module
      STRATA_DECLARE_HANDLE(HSemaphore); // Handle to a semaphore
      STRATA_DECLARE_HANDLE(HReadWriteLock); // Handle to a read-write lock
      STRATA_DECLARE_HANDLE(HTimer); // Handle to a timer
      STRATA_DECLARE_HANDLE(HPipe); // Handle to a unidirectional IPC byte stream
      STRATA_DECLARE_HANDLE(HChannel); // Handle to a bidirectional IPC message endpoint
      STRATA_DECLARE_HANDLE(HPort); // Handle to a general I/O port
      STRATA_DECLARE_HANDLE(HIoCompletionPort); // Handle to a completion port
      STRATA_DECLARE_HANDLE(HEventQueue); // Handle to an event-polling queue
      STRATA_DECLARE_HANDLE(HJob); // Handle to a job
      STRATA_DECLARE_HANDLE(HInterrupt); // Handle to a CPU interrupt
      STRATA_DECLARE_HANDLE(HDirectMemAccessBuff); // Handle to a DMA buffer
      STRATA_DECLARE_HANDLE(HToken); // Handle to a security token

      // undeclare to prevent macro leakage inside of other headers that could include this file (which will probably be alot of them)
      #undef STRATA_DECLARE_HANDLE
   }

   namespace statuses {
      // so i dont have to qualify everything here
      using integers::U32;
      using integers::I32;

      // Status return codes
      // Layout: 2 severity bits, 6 subsystem bits, and 24 code bits
      // The result is stored as a signed 32-bit integer
      using Status = I32;
      using Pstatus = Status*;

      inline constexpr U32 STRATA_SEVERITY_SUCCESS = 0x0U;
      inline constexpr U32 STRATA_SEVERITY_INFO = 0x1U;
      inline constexpr U32 STRATA_SEVERITY_WARNING = 0x2U;
      inline constexpr U32 STRATA_SEVERITY_ERROR = 0x3U;

      inline constexpr U32 STRATA_CORE = 0x00U;
      inline constexpr U32 STRATA_MMU = 0x01U;
      inline constexpr U32 STRATA_SCHED = 0x02U;
      inline constexpr U32 STRATA_IPC = 0x03U;
      inline constexpr U32 STRATA_FILESYS = 0x04U;
      inline constexpr U32 STRATA_DRIVER = 0x05U;
      inline constexpr U32 STRATA_NETWORK = 0x06U;
      inline constexpr U32 STRATA_SYSTEM = 0x07U;
      inline constexpr U32 STRATA_SECURITY = 0x08U;
      inline constexpr U32 STRATA_LOADER = 0x09U; // Libraries and modules
      inline constexpr U32 STRATA_INTERRUPT = 0x0AU;
      inline constexpr U32 STRATA_TIMER = 0x0BU;
      inline constexpr U32 STRATA_IO = 0x0CU;

      [[nodiscard]] constexpr Status makeStatus(U32 severity, U32 statusLevel, U32 code) noexcept {
        const U32 value = ((severity & 0x3U) << 30U) | ((statusLevel & 0x3FU) << 24U) | (code & 0xFFFFFFU);
         // so that value representation is preserved when interpretted as signed
        return std::bit_cast<Status>(value);
      }

      [[nodiscard]] constexpr bool statusOk(const Status status) noexcept {
         return status >= 0;
      }
      [[nodiscard]] constexpr bool statusFailed(const Status status) noexcept {
         return status < 0;
      }

      [[nodiscard]] constexpr U32 statusSeverity(const Status status) noexcept {
        return (static_cast<U32>(status) >> 30U) & 0x3U;
      }

      [[nodiscard]] constexpr U32 statusStrata(const Status status) noexcept {
        return (static_cast<U32>(status) >> 24U) & 0x3FU;
      }

      [[nodiscard]] constexpr U32 statusCode(const Status status) noexcept {
        return static_cast<U32>(status) & 0xFFFFFFU;
      }

      // Define status values
      inline constexpr Status STATUS_SUCCESS = makeStatus(STRATA_SEVERITY_SUCCESS, STRATA_CORE, 0x000000U);
      inline constexpr Status STATUS_PENDING = makeStatus(STRATA_SEVERITY_INFO, STRATA_CORE, 0x000001U);
      inline constexpr Status STATUS_GENERIC_ERROR = makeStatus(STRATA_SEVERITY_ERROR, STRATA_CORE, 0x000001U);
      inline constexpr Status STATUS_INVALID_PARAMETER_ERROR = makeStatus(STRATA_SEVERITY_ERROR, STRATA_CORE, 0x000002U);
      inline constexpr Status STATUS_OUT_OF_MEMORY_ERROR = makeStatus(STRATA_SEVERITY_ERROR, STRATA_MMU, 0x000001U);
      inline constexpr Status STATUS_ACCESS_DENIED_ERROR = makeStatus(STRATA_SEVERITY_ERROR, STRATA_CORE, 0x000003U);
      inline constexpr Status STATUS_NOT_FOUND_ERROR = makeStatus(STRATA_SEVERITY_ERROR, STRATA_CORE, 0x000004U);
      inline constexpr Status STATUS_ALREADY_EXISTS_ERROR = makeStatus(STRATA_SEVERITY_ERROR, STRATA_CORE, 0x000005U);
      inline constexpr Status STATUS_INVALID_HANDLE_ERROR = makeStatus(STRATA_SEVERITY_ERROR, STRATA_CORE, 0x000006U);
      inline constexpr Status STATUS_NOT_IMPLEMENTED_ERROR = makeStatus(STRATA_SEVERITY_ERROR, STRATA_SYSTEM, 0x000001U);
      inline constexpr Status STATUS_TIMEOUT_ERROR = makeStatus(STRATA_SEVERITY_ERROR, STRATA_SCHED, 0x000001U);
      inline constexpr Status STATUS_BUFFER_TOO_SMALL_ERROR = makeStatus(STRATA_SEVERITY_ERROR, STRATA_CORE, 0x000007U);
      inline constexpr Status STATUS_IO_FAILURE_ERROR = makeStatus(STRATA_SEVERITY_ERROR, STRATA_DRIVER, 0x000001U);
      inline constexpr Status STATUS_BAD_IMAGE_ERROR = makeStatus(STRATA_SEVERITY_ERROR, STRATA_LOADER, 0x000001U);
   }

   // Selectively export certain, frequently used types so that not everything needs the fully qualified handle all of the time
   // Integer types
   using integers::U8;
   using integers::Pu8;
   using integers::I8;
   using integers::Pi8;
   using integers::U16;
   using integers::Pu16;
   using integers::I16;
   using integers::Pi16;
   using integers::U32;
   using integers::Pu32;
   using integers::I32;
   using integers::Pi32;
   using integers::U64;
   using integers::Pu64;
   using integers::I64;
   using integers::Pi64;

   // core types
   using core::Void;
   using core::Pvoid;
   using core::Nptr;
   using core::Nnptr;
   using core::Optnptr;

   // boolean types
   using boolean::Bool;
   using boolean::Pbool;
   using boolean::TRUE;
   using boolean::FALSE;

   // handle types
   using handles::Handle;
   using handles::Phandle;

   // status types
   using statuses::Status;
   using statuses::Pstatus;
}

// Compile time architecture and ABI checks
static_assert(sizeof(strata::types::core::Pvoid) == 8, "64-bit target architecture required");
static_assert(sizeof(strata::types::longs::Long) == 8, "Long must be 8 bytes");
static_assert(sizeof(strata::types::boolean::Bool) == 1, "Bool must be 1 byte");
static_assert(sizeof(strata::types::handles::Handle) == 8, "Handle must be 8 bytes");
static_assert(sizeof(strata::types::handles::HFile) == 8, "Opaque handles must be 8 bytes");
static_assert(sizeof(strata::types::statuses::Status) == 4, "Status must be 4 bytes");
static_assert(sizeof(strata::types::size::Size) == 8, "Size must be 8 bytes");
static_assert(sizeof(strata::types::size::Ssize) == 8, "Ssize must be 8 bytes");
static_assert(sizeof(strata::types::pointers::Uptr) == 8, "Unsigned Pointer-sized integer types must be 8 bytes");
static_assert(sizeof(strata::types::pointers::Iptr) == 8, " Signed Pointer-size integer types must be 8 bytes");
