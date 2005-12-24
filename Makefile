# Copyright (C) 2002 Stefan Sinnige.
# 
# This library is free software; you can redistribute it and/or
# modify it under the terms of the GNU Lesser General Public
# License as published by the Free Software Foundation; either
# version 2.1 of the License, or (at your option) any later version.
# 
# This library is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
# Lesser General Public License for more details.
# 
# You should have received a copy of the GNU Lesser General Public
# License along with this library; if not, write to the Free Software
# Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA

SUBDIRS=doc src test

all: make-all

clean:
	for dir in $(SUBDIRS); do \
		$(MAKE) -C $$dir clean; \
	done

distclean:
	rm  -f config.log config.make config.status 
	rm -rf autom4te.cache include lib sis
	for dir in $(SUBDIRS); do \
		$(MAKE) -C $$dir distclean; \
	done

make-all: \
	make-gnu \
	make-lib \
	make-src \
	make-test

make-gnu:
	$(MAKE) -C GNU

make-lib:
	$(MAKE) -C lib 

make-src:
	$(MAKE) -C src 

make-test:
	$(MAKE) -C test 

make-tgz:
	tar --directory=.. --create --file=episode.tar --files-from=FILES
	gzip episode.tar

install:
	(cd include; cp -pr . /usr/local/arm/arm-epoc-pe/include)

# vi: noexpandtab ts=4

