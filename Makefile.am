## Process this file with automake to produce Makefile.in
## Created by Anjuta

SUBDIRS = src data extra

zazdocdir = ${prefix}/doc/zaz
zazdoc_DATA = \
	README\
	COPYING\
	AUTHORS\
	ChangeLog\
	INSTALL\
	NEWS


EXTRA_DIST = $(zazdoc_DATA) \
	$(shared_data_DATA) \
	zaz.anjuta\
	win32.zip

# Remove doc directory on uninstall
uninstall-local:
	-rm -r $(zazdocdir)
