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

all: make-arm make-emu

clean: clean-arm clean-emu

distclean:
	$(MAKE) -f Makefile.arm distclean
	$(MAKE) -f Makefile.emu distclean

make-arm:
	if ! test -d arm; then mkdir arm; fi
	$(MAKE) -f Makefile.arm

make-emu:
	if ! test -d emu; then mkdir emu; fi
	$(MAKE) -f Makefile.emu

clean-arm: 
	$(MAKE) -f Makefile.arm clean

clean-emu: 
	$(MAKE) -f Makefile.emu clean

# vi: ai noexpandtab

