// Rust implementation of types.h and types.hpp
#![allow(non_camel_case_types)]
#![allow(non_snake_case)]
#![allow(non_upper_case_globals)]
#![no_std]

// General Rule: Anything that has P prefixed onto it represents a pointer, U represents the unsigned version of the type,
// and I or S represents the signed version of the type
mod strataOS_types {
  mod core_types {
    use core::ffi::c_void;
    use core::ptr::NonNull;

    // Core and Null Definitions
    pub type Void = ();
    pub type Pvoid = *mut c_void;
    // Rust has no direct nullptr_t equivalent so at this time, this isnt intended to by C ABI compatible as this is
    //Optional, guaranteed-non-null pointer when present
    pub type Optnptr = Option<NonNull<c_void>>;
    // because of the reason above, this is a guaranteed non-null pointer
    pub type Nnptr = NonNull<c_void>;
    // A zero sized marker type for a null pointer
    #[repr(C)] pub struct Nptr;

    // Neither of these are a direct equivalent to C++ nullptr type because Rust doesnt have a null representation built in
    // A non-mutable C-ABI compatible null ptr type
    pub type NMCNullPtr = *const c_void;
    // the mutable version
    pub type MCNullPtr = *mut c_void;
  }

  // Expose them
  pub use self::core_types::*;

  mod boolean_types {
    // Boolean Type Definitions
    pub type Bool = u8;
    pub type Pbool = *mut Bool;
    pub const TRUE: Bool = 1;
    pub const FALSE: Bool = 0;
  }

  // Expose them
  pub use self::boolean_types::*;

  mod integer_types {
    // 8-bit Integer Definitions
    pub type U8 = u8;
    pub type Pu8 = *mut U8;
    pub type I8 = i8;
    pub type Pi8 = *mut I8;

    // 16-bit Integer Definitions
    pub type U16 = u16;
    pub type Pu16 = *mut U16;
    pub type I16 = i16;
    pub type Pi16 = *mut I16;

    // 32-bit Integer Definitions
    pub type U32 = u32;
    pub type Pu32 = *mut U32;
    pub type I32 = i32;
    pub type Pi32 = *mut I32;

    // 64-bit Integer Definitions
    pub type U64 = u64;
    pub type Pu64 = *mut U64;
    pub type I64 = i64;
    pub type Pi64 = *mut I64;
  }

  pub use self::integer_types::*;

  mod byte_types {
    // Byte Definitions
    pub type Byte = u8;
    pub type Pbyte = *mut Byte;
    pub type Ubyte = u8;
    pub type Pubyte = *mut Ubyte;
    pub type Sbyte = i8;
    pub type Psbyte = *mut Sbyte;
  }

  pub use self::byte_types::*;

  mod char_types {
    use core::ffi::c_char;

    // Character Definitions
    pub type Char = c_char;
    pub type Pchar = *mut Char;
    pub type Schar = i8;
    pub type Pschar = *mut Schar;
    pub type Uchar = u8;
    pub type Puchar = *mut Uchar;
  }

  pub use self::char_types::*;

  mod short_types {
    // Short Definitions
    pub type Short = i16;
    pub type Pshort = *mut Short;
    pub type Sshort = i16;
    pub type Psshort = *mut Sshort;
    pub type Ushort = u16;
    pub type Pushort = *mut Ushort;
  }

  pub use self::short_types::*;

  mod long_types {
    // Long definitions
    pub type Long = i64;
    pub type Plong = *mut Long;
    pub type Slong = i64;
    pub type Pslong = *mut Slong;
    pub type Ulong = u64;
    pub type Pulong = *mut Ulong;
    pub type Llong = i64;
    pub type Pllong = *mut Llong;
    pub type Sllong = i64;
    pub type Psllong = *mut Sllong;
    pub type Ullong = u64;
    pub type Pullong = *mut Ullong;
  }

  pub use self::long_types::*;

  // Enable the Cargo feature to omit floating point alias types in the core kernel sections
  // They can use FPU/SSE/AVX registers, which are not necessarily saved during a context switch
  #[cfg(not(feature = "strata-kernel-core-types"))]
  mod floating_point_types {
    pub type Float = f32;
    pub type Pfloat = *mut Float;
    pub type Double = f64;
    pub type Pdouble = *mut Double;

    // Rust has no portable primitive equivalent to C++ `long double`.
    // f64 is used as an explicit approximation; it may have less precision
    pub type Ldouble = f64;
    pub type Pldouble = *mut Ldouble;
  }

  #[cfg(not(feature = "strata-kernel-core-types"))]
  pub use self::floating_point_types::*;

  mod size_types {
    // Size Type Definitions
    pub type Size = u64;
    pub type Psize = *mut Size;
    pub type Ssize = i64;
    pub type Pssize = *mut Ssize;
  }

  pub use self::size_types::*;

  mod pointer_types {
    // Pointer Type Definitions
    pub type Uptr = usize;
    pub type Puptr = *mut Uptr;
    pub type Iptr = isize;
    pub type Piptr = *mut Iptr;
  }

  pub use self::pointer_types::*;

  mod string_types {
    use core::ffi::c_char;

    // String Type Definitions
    // String treated as characters to preserve C ABI
    pub type Str = *mut c_char;
    pub type Pstr = *mut Str;
    pub type Cstr = *const c_char;
    pub type Pcstr = *mut Cstr;
    pub type Wstr = *mut u16; // wide string
    pub type Pwstr = *mut Wstr;
    pub type Cwstr = *const u16; // constant string
    pub type Pcwstr = *mut Cwstr;
  }

  pub use self::string_types::*;

  mod handle_types {
    // Generic Handle definitions
    pub type Handle = super::Pvoid;
    pub type Phandle = *mut Handle;

    // Never dereference this value
    pub const INVALID_HANDLE: Handle = usize::MAX as Handle;

    #[must_use]
    #[inline]
    pub fn isValidHandle(handle: Handle) -> bool {
      !handle.is_null() && handle != INVALID_HANDLE
    }

    // Distinct opaque handle wrappers. repr(transparent) preserves pointer ABI
    macro_rules! strata_declare_handle {
      ($name:ident, $opaque:ident, $pointer_name:ident) => {
        #[repr(C)]
        pub struct $opaque { _private: [u8; 0]}

        #[repr(transparent)]
        #[derive(Clone, Copy, Debug, Eq, PartialEq, Hash)]
        pub struct $name(*mut $opaque);

        impl $name {
          #[must_use]
          #[inline]
          pub const fn from_ptr(ptr: *mut $opaque) -> Self { Self(ptr) }

          #[must_use]
          #[inline]
          pub const fn as_ptr(self) -> *mut $opaque { self.0 }

          #[must_use]
          #[inline]
          pub const fn is_null(self) -> bool { self.0.is_null() }
        }

        pub type $pointer_name  = *mut $name;
      };
    }

    // Order is: HANDLE_NAME, OPAQUE_NAME, POINTER_NAME
    strata_declare_handle!(HProcess, H_PROCESS__, PH_PROCESS);
    strata_declare_handle!(HThread, H_THREAD__, PH_THREAD);
    strata_declare_handle!(HFile, H_FILE__, PH_FILE);
    strata_declare_handle!(HDirectory, H_DIRECTORY__, PH_DIRECTORY);
    strata_declare_handle!(HDevice, H_DEVICE__, PH_DEVICE);
    strata_declare_handle!(HSocket, H_SOCKET__, PH_SOCKET);
    strata_declare_handle!(HEvent, H_EVENT__, PH_EVENT);
    strata_declare_handle!(HMutex, H_MUTEX__, PH_MUTEX);
    strata_declare_handle!(HVirtMemObj, H_VIRT_MEM_OBJ__, PH_VIRT_MEM_OBJ);
    strata_declare_handle!(HMemSection, H_MEM_SECTION__, PH_MEM_SECTION);
    strata_declare_handle!(HVirtAddSpace, H_VIRT_ADD_SPACE__, PH_VIRT_ADD_SPACE);
    strata_declare_handle!(HDriverMod, H_DRIVER_MOD__, PH_DRIVER_MOD);
    strata_declare_handle!(HLibraryMod, H_LIBRARY_MOD__, PH_LIBRARY_MOD);
    strata_declare_handle!(HSemaphore, H_SEMAPHORE__, PH_SEMAPHORE);
    strata_declare_handle!(HReadWriteLock, H_READ_WRITE_LOCK__, PH_READ_WRITE_LOCK);
    strata_declare_handle!(HTimer, H_TIMER__, PH_TIMER);
    strata_declare_handle!(HPipe, H_PIPE__, PH_PIPE);
    strata_declare_handle!(HChannel, H_CHANNEL__, PH_CHANNEL);
    strata_declare_handle!(HPort, H_PORT__, PH_PORT);
    strata_declare_handle!(HIoCompletionPort, H_IO_COMPLETION_PORT__, PH_IO_COMPLETION_PORT);
    strata_declare_handle!(HEventQueue, H_EVENT_QUEUE__, PH_EVENT_QUEUE);
    strata_declare_handle!(HJob, H_JOB__, PH_JOB);
    strata_declare_handle!(HInterrupt, H_INTERRUPT__, PH_INTERRUPT);
    strata_declare_handle!(HDirectMemAccessBuff, H_DIRECT_MEM_ACCESS_BUFF__, PH_DIRECT_MEM_ACCESS_BUFF);
    strata_declare_handle!(HToken, H_TOKEN__, PH_TOKEN);
  }

  pub use self::handle_types::*;

  mod status_types {
    use super::{I32, U32};

    // Status Definitions
    pub type Status = I32;
    pub type Pstatus = *mut Status;

    // Status return codes
    // Layout: 2 severity bits, 6 subsystem bits, and 24 code bits
    // The result is stored as a signed 32-bit integer
    pub const STRATA_SEVERITY_SUCCESS: U32 = 0x0;
    pub const STRATA_SEVERITY_INFO: U32 = 0x1;
    pub const STRATA_SEVERITY_WARNING: U32 = 0x2;
    pub const STRATA_SEVERITY_ERROR: U32 = 0x3;

    // The strata where the status occurred in
    pub const STRATA_CORE: U32 = 0x00;
    pub const STRATA_MMU: U32 = 0x01;
    pub const STRATA_SCHED: U32 = 0x02;
    pub const STRATA_IPC: U32 = 0x03;
    pub const STRATA_FILESYS: U32 = 0x04;
    pub const STRATA_DRIVER: U32 = 0x05;
    pub const STRATA_NETWORK: U32 = 0x06;
    pub const STRATA_SYSTEM: U32 = 0x07;
    pub const STRATA_SECURITY: U32 = 0x08;
    pub const STRATA_LOADER: U32 = 0x09; // For modules and library related things
    pub const STRATA_INTERRUPT: U32 = 0x0A;
    pub const STRATA_TIMER: U32 = 0x0B;
    pub const STRATA_IO: U32 = 0x0C;

    // Makes a makeStatus
    #[must_use]
    #[inline]
    pub const fn makeStatus(severity: U32, statusLevel: U32, statusCode: U32) -> Status {
      let bits: U32 = ((severity & 0x3) << 30) | ((statusLevel & 0x3F) << 24) | (statusCode & 0x00FF_FFFF);
      bits as Status
    }

    #[must_use]
    #[inline]
    pub const fn statusOk(status: Status) -> bool { status >= 0 }

    #[must_use]
    #[inline]
    pub const fn statusFailed(status: Status) -> bool { status < 0 }

    #[must_use]
    #[inline]
    pub const fn statusSeverity(status: Status) -> U32 { ((status as U32) >> 30) & 0x3 }

    #[must_use]
    #[inline]
    pub const fn statusStrata(status: Status) -> U32 { ((status as U32) >> 24) & 0x3F }

    #[must_use]
    #[inline]
    pub const fn statusCode(status: Status) -> U32 { (status as U32) & 0x00FF_FFFF}

    // All error states as they currently are
    pub const STATUS_SUCCESS: Status = makeStatus(STRATA_SEVERITY_SUCCESS, STRATA_CORE, 0x000000);
    pub const STATUS_PENDING: Status = makeStatus(STRATA_SEVERITY_INFO, STRATA_CORE, 0x000001);
    pub const STATUS_GENERIC_ERROR: Status = makeStatus(STRATA_SEVERITY_ERROR, STRATA_CORE, 0x000001);
    pub const STATUS_INVALID_PARAMETER_ERROR: Status = makeStatus(STRATA_SEVERITY_ERROR, STRATA_CORE, 0x000002);
    pub const STATUS_OUT_OF_MEMORY_ERROR: Status = makeStatus(STRATA_SEVERITY_ERROR, STRATA_MMU, 0x000001);
    pub const STATUS_ACCESS_DENIED_ERROR: Status = makeStatus(STRATA_SEVERITY_ERROR, STRATA_CORE, 0x000003);
    pub const STATUS_NOT_FOUND_ERROR: Status = makeStatus(STRATA_SEVERITY_ERROR, STRATA_CORE, 0x000004);
    pub const STATUS_ALREADY_EXISTS_ERROR: Status = makeStatus(STRATA_SEVERITY_ERROR, STRATA_CORE, 0x000005);
    pub const STATUS_INVALID_HANDLE_ERROR: Status = makeStatus(STRATA_SEVERITY_ERROR, STRATA_CORE, 0x000006);
    pub const STATUS_NOT_IMPLEMENTED_ERROR: Status = makeStatus(STRATA_SEVERITY_ERROR, STRATA_SYSTEM, 0x000001);
    pub const STATUS_TIMEOUT_ERROR: Status = makeStatus(STRATA_SEVERITY_ERROR, STRATA_SCHED, 0x000001);
    pub const STATUS_BUFFER_TOO_SMALL_ERROR: Status = makeStatus(STRATA_SEVERITY_ERROR, STRATA_CORE, 0x000007);
    pub const STATUS_IO_FAILURE_ERROR: Status = makeStatus(STRATA_SEVERITY_ERROR, STRATA_DRIVER, 0x000001);
    pub const STATUS_BAD_IMAGE_ERROR: Status = makeStatus(STRATA_SEVERITY_ERROR, STRATA_LOADER, 0x000001);
  }

  pub use self::status_types::*;
}

pub use self::strataOS_types::*;

// Compile time architecture checks
const _: () = {
  assert!(size_of::<Pvoid>() == 8, "64-bit target architecture required");
  assert!(size_of::<Long>() == 8, "Long must be 8 bytes");
  assert!(size_of::<Bool>() == 1, "Bool must be 1 byte");
  assert!(size_of::<Handle>() == 8, "Handle must be 8 bytes");
  assert!(size_of::<HFile>() == 8, "Opaque handles must be 8 bytes");
  assert!(size_of::<Status>() == 4, "Status must be 4 bytes");
  assert!(size_of::<Size>() == 8, "Size must be 8 bytes");
  assert!(size_of::<Ssize>() == 8, "Ssize must be 8 bytes");
  assert!(size_of::<Uptr>() == 8, "Uptr must be 8 bytes");
  assert!(size_of::<Iptr>() == 8, "Iptr must be 8 bytes");
};
