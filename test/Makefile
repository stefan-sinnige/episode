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

all: make-TestSuite make-arm make-emu

clean: clean-arm clean-emu

distclean:
	$(MAKE) -C TestSuite distclean
	$(MAKE) -f Makefile.arm distclean
	$(MAKE) -f Makefile.emu distclean

make-TestSuite:
	$(MAKE) -C TestSuite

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

#
# Create the DSP that can be used with Visual Studio 6. Since this is a
# generated file from this Makefile, we ensure that we have one source
# makefile (this one right here) that can be used for both command line
# developing and building as with the Visual Studio IDE.
#

DSP=test.dsp
test.dsp:
	@echo Creating $(DSP)
	@echo "# Microsoft Developer Studio Project File - Name=\"isoiec9899\" - Package Owner=<4>" > $(DSP)
	@echo "# Microsoft Developer Studio Generated Build File, Format Version 6.00" >> $(DSP)
	@echo "# ** DO NOT EDIT **" >> $(DSP)
	@echo >> $(DSP)
	@echo "# TARGTYPE \"Win32 (x86) External Target\" 0x0106" >> $(DSP)
	@echo >> $(DSP)
	@echo "CFG=testisoiec9899 - EPOC arm" >> $(DSP)
	@echo "!MESSAGE This is not a valid makefile. To build this project using NMAKE," >> $(DSP)
	@echo "!MESSAGE use the Export Makefile command and run" >> $(DSP)
	@echo "!MESSAGE " >> $(DSP)
	@echo "!MESSAGE NMAKE /f \"testisoiec9899.mak\"." >> $(DSP)
	@echo "!MESSAGE " >> $(DSP)
	@echo "!MESSAGE You can specify a configuration when running NMAKE" >> $(DSP)
	@echo "!MESSAGE by defining the macro CFG on the command line. For example:" >> $(DSP)
	@echo "!MESSAGE " >> $(DSP)
	@echo "!MESSAGE NMAKE /f \"testisoiec9899.mak\" CFG=\"test-isoiec9899 - EPOC arm\"" >> $(DSP)
	@echo "!MESSAGE " >> $(DSP)
	@echo "!MESSAGE Possible choices for configuration are:" >> $(DSP)
	@echo "!MESSAGE " >> $(DSP)
	@echo "!MESSAGE \"testisoiec9899 - Win32 emu\" (based on \"Win32 (x86) External Target\")" >> $(DSP)
	@echo "!MESSAGE \"testisoiec9899 - EPOC arm\" (based on \"Win32 (x86) External Target\")" >> $(DSP)
	@echo "!MESSAGE " >> $(DSP)
	@echo >> $(DSP)
	@echo "# Begin Project" >> $(DSP)
	@echo "# PROP AllowPerConfigDependencies 0" >> $(DSP)
	@echo "# PROP Scc_ProjName \"\"" >> $(DSP)
	@echo "# PROP Scc_LocalPath \"\"" >> $(DSP)
	@echo >> $(DSP)
	@echo "!IF  \"\$$(CFG)\" == \"testisoiec9899 - Win32 emu\"" >> $(DSP)
	@echo >> $(DSP)
	@echo "# PROP BASE Use_MFC 0" >> $(DSP)
	@echo "# PROP BASE Use_Debug_Libraries 1" >> $(DSP)
	@echo "# PROP BASE Output_Dir \"emu\"" >> $(DSP)
	@echo "# PROP BASE Intermediate_Dir \"emu\"" >> $(DSP)
	@echo "# PROP BASE Cmd_Line \"make emu\"" >> $(DSP)
	@echo "# PROP BASE Rebuild_Opt \"clean all\"" >> $(DSP)
	@echo "# PROP BASE Target_File \"isoiec9899.lib\"" >> $(DSP)
	@echo "# PROP BASE Bsc_Name \""\" >> $(DSP)
	@echo "# PROP BASE Target_Dir \"\"" >> $(DSP)
	@echo "# PROP Use_MFC 0" >> $(DSP)
	@echo "# PROP Use_Debug_Libraries 1" >> $(DSP)
	@echo "# PROP Output_Dir \"emu\"" >> $(DSP)
	@echo "# PROP Intermediate_Dir \"emu\"" >> $(DSP)
	@echo "# PROP Cmd_Line \"make make-emu\"" >> $(DSP)
	@echo "# PROP Rebuild_Opt \"make-clean make-emu\"" >> $(DSP)
	@echo "# PROP Target_File \"testisoiec9899.exe\"" >> $(DSP)
	@echo "# PROP Bsc_Name \"\"" >> $(DSP)
	@echo "# PROP Target_Dir \"\"" >> $(DSP)
	@echo >> $(DSP)
	@echo "!ELSEIF  \"\$$(CFG)\" == \"testisoiec9899 - EPOC arm\"" >> $(DSP)
	@echo >> $(DSP)
	@echo "# PROP BASE Use_MFC 0" >> $(DSP)
	@echo "# PROP BASE Use_Debug_Libraries 1" >> $(DSP)
	@echo "# PROP BASE Output_Dir \"arm\"" >> $(DSP)
	@echo "# PROP BASE Intermediate_Dir \"arm\"" >> $(DSP)
	@echo "# PROP BASE Cmd_Line \"make emu\"" >> $(DSP)
	@echo "# PROP BASE Rebuild_Opt \"clean all\"" >> $(DSP)
	@echo "# PROP BASE Target_File \"testisoiec9899.exe\"" >> $(DSP)
	@echo "# PROP BASE Bsc_Name \"\"" >> $(DSP)
	@echo "# PROP BASE Target_Dir \"\"" >> $(DSP)
	@echo "# PROP Use_MFC 0" >> $(DSP)
	@echo "# PROP Use_Debug_Libraries 1" >> $(DSP)
	@echo "# PROP Output_Dir \"arm\"" >> $(DSP)
	@echo "# PROP Intermediate_Dir \"arm\"" >> $(DSP)
	@echo "# PROP Cmd_Line \"make make-arm\"" >> $(DSP)
	@echo "# PROP Rebuild_Opt \"make-clean make-arm\"" >> $(DSP)
	@echo "# PROP Target_File \"testisoiec9899.exe\"" >> $(DSP)
	@echo "# PROP Bsc_Name \"\"" >> $(DSP)
	@echo "# PROP Target_Dir \"\"" >> $(DSP)
	@echo >> $(DSP)
	@echo "!ENDIF " >> $(DSP)
	@echo >> $(DSP)
	@echo "# Begin Target" >> $(DSP)
	@echo >> $(DSP)
	@echo "# Name \"testisoiec9899 - Win32 emu\"" >> $(DSP)
	@echo "# Name \"testisoiec9899 - EPOC arm\"" >> $(DSP)
	@echo >> $(DSP)
	@echo "!IF  \"\$$(CFG)\" == \"testisoiec9899 - Win32 emu\"" >> $(DSP)
	@echo >> $(DSP)
	@echo "!ELSEIF  \"\$$(CFG)\" == \"testisoiec9899 - EPOC arm\"" >> $(DSP)
	@echo >> $(DSP)
	@echo "!ENDIF " >> $(DSP)
	@echo >> $(DSP)
	@echo "# Begin Group \"Source Files\"" >> $(DSP)
	@echo >> $(DSP)
	@echo "# PROP Default_Filter \"cpp;c\"" >> $(DSP)
	@for i in `ls *.c`; do \
	    echo "# Begin Source File" >> $(DSP); \
		echo >> $(DSP); \
		echo "SOURCE=.\\$$i" >> $(DSP); \
	    echo "# End Source File" >> $(DSP); \
	done
	@echo "# End Group" >> $(DSP)
	@echo "# End Target" >> $(DSP)
	@echo "# End Project" >> $(DSP)
	unix2dos $(DSP)

# vi: ai noexpandtab

