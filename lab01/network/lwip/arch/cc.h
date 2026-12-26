
#ifndef LWIP_ARCH_CC_H
#define LWIP_ARCH_CC_H

#include <stdint.h>
#include <stddef.h>
#include <inttypes.h>

/* Integer types */
typedef uint8_t   u8_t;
typedef int8_t    s8_t;
typedef uint16_t  u16_t;
typedef int16_t   s16_t;
typedef uint32_t  u32_t;
typedef int32_t   s32_t;

/* Printf format specifiers */
#define U16_F "u"
#define S16_F "d"
#define X16_F "x"
#define U32_F "lu"
#define S32_F "ld"
#define X32_F "lx"

#define SZT_F "u"

/* Compiler attributes */
#define PACK_STRUCT_BEGIN
#define PACK_STRUCT_END
#define PACK_STRUCT_STRUCT __attribute__((packed))
#define PACK_STRUCT_FIELD(x) x

#define LWIP_PLATFORM_DIAG(x) do { } while (0)
#define LWIP_PLATFORM_ASSERT(x) do { while (1) {} } while (0)

/* Byte order */
#define BYTE_ORDER LITTLE_ENDIAN

/* Critical sections: single-threaded NO_SYS mode */
#define SYS_ARCH_DECL_PROTECT(lev) unsigned long lev
#define SYS_ARCH_PROTECT(lev)      do { (void)(lev); } while (0)
#define SYS_ARCH_UNPROTECT(lev)    do { (void)(lev); } while (0)

#endif
