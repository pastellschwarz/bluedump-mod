/*
 * ogc_compat.c
 *
 * Compatibility shims for the prebuilt portlibs/lib/libruntimeiospatch.a.
 *
 * That library was built against an older libogc that exported
 * DCFlushRange() and ICInvalidateRange() as regular functions. Current
 * libogc makes DCFlushRange() an inline function and maps
 * ICInvalidateRange() to the PPCICacheInvalidate symbol, so the library's
 * references to the old symbol names would be left unresolved at link time.
 *
 * Do not include <ogc/cache.h> here: it declares both names differently.
 */

#include <tuxedo/ppc/cache.h>

void DCFlushRange(void *startaddress, unsigned int len)
{
	PPCDCacheFlush(startaddress, len);
}

void ICInvalidateRange(void *startaddress, unsigned int len)
{
	PPCICacheInvalidate(startaddress, len);
}
