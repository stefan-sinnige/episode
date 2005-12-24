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

EXE=.exe

#
# The binutils and gcc base directory names.
#

BINUTILS_BASE_DIR=binutils-2.12.1
GCC_BASE_DIR=gcc-2.95.3
INSTALLDIR=/usr/local
#INSTALLDIR=$(PWD)/usr/local/arm

#
# Diff and patch flags
#

DIFF_FLAGS=-Naur
DIFF_EXTRA_FLAGS=--strip-trailing-cr
PATCH_FLAGS=-p1 -Nb
PATCH_EXTRA_FLAGS=

all: \
	cross

cross: \
	binutils \
	gcc

#
# Making the binutils
#

INSTALLED_BINUTILS=\
	$(INSTALLDIR)/bin/arm-epoc-pe-ar$(EXE) \
	$(INSTALLDIR)/bin/arm-epoc-pe-as$(EXE) \
	$(INSTALLDIR)/bin/arm-epoc-pe-c++filt$(EXE) \
	$(INSTALLDIR)/bin/arm-epoc-pe-dlltool$(EXE) \
	$(INSTALLDIR)/bin/arm-epoc-pe-gasp$(EXE) \
	$(INSTALLDIR)/bin/arm-epoc-pe-ld$(EXE) \
	$(INSTALLDIR)/bin/arm-epoc-pe-nm$(EXE) \
	$(INSTALLDIR)/bin/arm-epoc-pe-objcopy$(EXE) \
	$(INSTALLDIR)/bin/arm-epoc-pe-objdump$(EXE) \
	$(INSTALLDIR)/bin/arm-epoc-pe-ranlib$(EXE) \
	$(INSTALLDIR)/bin/arm-epoc-pe-size$(EXE) \
	$(INSTALLDIR)/bin/arm-epoc-pe-strings$(EXE) \
	$(INSTALLDIR)/bin/arm-epoc-pe-strip$(EXE) 

binutils: configure-binutils
	build=false; \
	for f in $(INSTALLED_BINUTILS); do \
		if [ ! -f $$f ]; then \
			echo MISSING $$f; \
			build=true; \
			break; \
		fi; \
	done; \
	if [ $${build} = true ]; then \
		cd $(BINUTILS_BASE_DIR); \
		make; \
		make install; \
		cd ..; \
		break; \
	fi

configure-binutils: $(BINUTILS_BASE_DIR) 
	if [ ! -f $(BINUTILS_BASE_DIR)/Makefile ]; then \
		cd $(BINUTILS_BASE_DIR); \
		./configure --host=i686-pc-cygwin \
					--target=arm-epoc-pe \
					--prefix=$(INSTALLDIR); \
		cd ..; \
	fi

clean-binutils:
	if [ -d $(BINUTILS_BASE_DIR) ]; then \
		make -C $(BINUTILS_BASE_DIR) clean; \
	fi

#
# Making the ARM GCC cross compiler for EPOC
#

INSTALLED_GCC=\
	$(INSTALLDIR)/bin/arm-epoc-pe-gcc$(EXE) 

gcc: configure-gcc
	build=false; \
	for f in $(INSTALLED_GCC); do \
		if [ ! -f $$f ]; then \
			build=true; \
			break; \
		fi; \
	done; \
	if [ $${build} = true ]; then \
		cd $(GCC_BASE_DIR); \
		make; \
		make install; \
		cd ..; \
		break; \
	fi
	
configure-gcc: $(GCC_BASE_DIR)
	if [ ! -f $(GCC_BASE_DIR)/Makefile ]; then \
		cd $(GCC_BASE_DIR); \
		./configure --host=i686-pc-cygwin \
					--target=arm-epoc-pe \
					--enable-languages=c,c++ \
					--disable-threads \
					--prefix=$(INSTALLDIR); \
		cd ..; \
	fi

clean-gcc:
	if [ -d $(GCC_BASE_DIR) ]; then \
		make -C $(GCC_BASE_DIR) clean; \
	fi

#
# The sources are extracted if they do not exist and the patches
# will be applied right after the extarction.
#

$(BINUTILS_BASE_DIR): sources/$(BINUTILS_BASE_DIR).tar.gz
	tar zxvf sources/$(BINUTILS_BASE_DIR).tar.gz
	patch $(PATCH_FLAGS) < patches/$(BINUTILS_BASE_DIR).patch

$(GCC_BASE_DIR): sources/$(GCC_BASE_DIR).tar.gz
	tar zxvf sources/$(GCC_BASE_DIR).tar.gz
	patch $(PATCH_FLAGS) < patches/$(GCC_BASE_DIR).patch

clean-sources:
	rm -rf $(BINUTILS_BASE_DIR)
	rm -rf $(GCC_BASE_DIR)

#
# Rules for patching
#
# Generating the patches requires the original in orig and the patched
# sources in local directories.
#
# Applying the generated patch files if the current working directory
# has both the binutils-2.12.1 and gcc-2.95.3 source directories and
# the patch files are in the patches directory:
#
#		patch --forward -p1 < patches/binutils-2.12.1.patch 
#		patch --forward -p1 < patches/gcc-2.95.3.patch
#

BINUTILS_PATCHED_FILES=\
	binutils/dlltool.c \
	ld/emultempl/pe.em

GCC_PATCHED_FILES=\
	Makefile.in \
	gcc/Makefile.in \
	gcc/cccp.c \
	gcc/configure \
	gcc/libgcc2.c \
	gcc/varasm.c \
	gcc/config/fp-bit.c \
	gcc/config/arm/arm.h \
	gcc/config/arm/epoc.h \
	gcc/config/arm/pe.c \
	gcc/config/arm/pe.h \
	gcc/config/arm/t-pe \
	gcc/cp/Make-lang.in \
	gcc/cp/exception.cc \
	gcc/cp/new.cc \
	gcc/cp/new.cc \
	gcc/cp/new1.cc \
	gcc/cp/rtti.c \
	gcc/cp/rtti.h \
	gcc/cp/tinfo.cc \
	gcc/cp/tinfo.h \
	gcc/cp/tinfo2.cc \
	gcc/cp/inc/typeinfo

make-patch: patches/$(BINUTILS_BASE_DIR).patch patches/$(GCC_BASE_DIR).patch

patches/$(BINUTILS_BASE_DIR).patch:
	@echo "Following files in $(BINUTILS_BASE_DIR) have been patched:"
	-@for file in $(BINUTILS_PATCHED_FILES); do \
	    echo -e "\t$$file";\
	    diff $(DIFF_FLAGS) $(DIFF_EXTRA_FLAGS) \
	         $(BINUTILS_BASE_DIR)/$$file.orig \
	         $(BINUTILS_BASE_DIR)/$$file >> $@.tmp;\
	done
	sed -e "s/--- bin/--- orig\/bin/" \
	    -e "s/+++ bin/+++ patched\/bin/" \
	    -e "s/\.orig//" $@.tmp > $@
	rm -rf $@.tmp

patches/$(GCC_BASE_DIR).patch:
	@echo "Following files in $(GCC_BASE_DIR) have been patched:"
	-@for file in $(GCC_PATCHED_FILES); do \
	    echo -e "\t$$file";\
	    diff $(DIFF_FLAGS) $(DIFF_EXTRA_FLAGS) \
	         $(GCC_BASE_DIR)/$$file.orig \
	         $(GCC_BASE_DIR)/$$file >> $@.tmp;\
	done
	sed -e "s/--- gcc/--- orig\/gcc/" \
	    -e "s/+++ gcc/+++ patched\/gcc/" \
	    -e "s/\.orig//" $@.tmp > $@
	rm -rf $@.tmp

# vi: set noexpandtab:
