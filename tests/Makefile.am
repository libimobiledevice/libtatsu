AM_CPPFLAGS = -I$(top_srcdir)/include $(libplist_CFLAGS)

check_PROGRAMS = test-rose-live-nonce
TESTS = $(check_PROGRAMS)

test_rose_live_nonce_SOURCES = test-rose-live-nonce.c
test_rose_live_nonce_LDADD = $(top_builddir)/src/libtatsu.la $(libplist_LIBS)
