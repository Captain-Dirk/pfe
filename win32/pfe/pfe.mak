# Microsoft Developer Studio Generated NMAKE File, Format Version 4.20
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Console Application" 0x0103

!IF "$(CFG)" == ""
CFG=pfe - Win32 Debug
!MESSAGE No configuration specified.  Defaulting to pfe - Win32 Debug.
!ENDIF 

!IF "$(CFG)" != "pfe - Win32 Release" && "$(CFG)" != "pfe - Win32 Debug"
!MESSAGE Invalid configuration "$(CFG)" specified.
!MESSAGE You can specify a configuration when running NMAKE on this makefile
!MESSAGE by defining the macro CFG on the command line.  For example:
!MESSAGE 
!MESSAGE NMAKE /f "pfe.mak" CFG="pfe - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "pfe - Win32 Release" (based on "Win32 (x86) Console Application")
!MESSAGE "pfe - Win32 Debug" (based on "Win32 (x86) Console Application")
!MESSAGE 
!ERROR An invalid configuration is specified.
!ENDIF 

!IF "$(OS)" == "Windows_NT"
NULL=
!ELSE 
NULL=nul
!ENDIF 
################################################################################
# Begin Project
# PROP Target_Last_Scanned "pfe - Win32 Debug"
RSC=rc.exe
CPP=cl.exe

!IF  "$(CFG)" == "pfe - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Target_Dir ""
OUTDIR=.\Release
INTDIR=.\Release

ALL : "$(OUTDIR)\pfe.exe" "$(OUTDIR)\pfe.bsc"

CLEAN : 
	-@erase "$(INTDIR)\4ed.obj"
	-@erase "$(INTDIR)\4ed.sbr"
	-@erase "$(INTDIR)\block.obj"
	-@erase "$(INTDIR)\block.sbr"
	-@erase "$(INTDIR)\core.obj"
	-@erase "$(INTDIR)\core.sbr"
	-@erase "$(INTDIR)\dblsub.obj"
	-@erase "$(INTDIR)\dblsub.sbr"
	-@erase "$(INTDIR)\debug.obj"
	-@erase "$(INTDIR)\debug.sbr"
	-@erase "$(INTDIR)\dictnry.obj"
	-@erase "$(INTDIR)\dictnry.sbr"
	-@erase "$(INTDIR)\double.obj"
	-@erase "$(INTDIR)\double.sbr"
	-@erase "$(INTDIR)\facility.obj"
	-@erase "$(INTDIR)\facility.sbr"
	-@erase "$(INTDIR)\file.obj"
	-@erase "$(INTDIR)\file.sbr"
	-@erase "$(INTDIR)\filesub.obj"
	-@erase "$(INTDIR)\filesub.sbr"
	-@erase "$(INTDIR)\floating.obj"
	-@erase "$(INTDIR)\floating.sbr"
	-@erase "$(INTDIR)\forth-83.obj"
	-@erase "$(INTDIR)\forth-83.sbr"
	-@erase "$(INTDIR)\lined.obj"
	-@erase "$(INTDIR)\lined.sbr"
	-@erase "$(INTDIR)\locals.obj"
	-@erase "$(INTDIR)\locals.sbr"
	-@erase "$(INTDIR)\lpf83.obj"
	-@erase "$(INTDIR)\lpf83.sbr"
	-@erase "$(INTDIR)\main.obj"
	-@erase "$(INTDIR)\main.sbr"
	-@erase "$(INTDIR)\memory.obj"
	-@erase "$(INTDIR)\memory.sbr"
	-@erase "$(INTDIR)\misc.obj"
	-@erase "$(INTDIR)\misc.sbr"
	-@erase "$(INTDIR)\search.obj"
	-@erase "$(INTDIR)\search.sbr"
	-@erase "$(INTDIR)\shell.obj"
	-@erase "$(INTDIR)\shell.sbr"
	-@erase "$(INTDIR)\showhelp.obj"
	-@erase "$(INTDIR)\showhelp.sbr"
	-@erase "$(INTDIR)\signals.obj"
	-@erase "$(INTDIR)\signals.sbr"
	-@erase "$(INTDIR)\string.obj"
	-@erase "$(INTDIR)\string.sbr"
	-@erase "$(INTDIR)\support.obj"
	-@erase "$(INTDIR)\support.sbr"
	-@erase "$(INTDIR)\sysdep.obj"
	-@erase "$(INTDIR)\sysdep.sbr"
	-@erase "$(INTDIR)\term-w32.obj"
	-@erase "$(INTDIR)\term-w32.sbr"
	-@erase "$(INTDIR)\term.obj"
	-@erase "$(INTDIR)\term.sbr"
	-@erase "$(INTDIR)\toolkit.obj"
	-@erase "$(INTDIR)\toolkit.sbr"
	-@erase "$(INTDIR)\unix.obj"
	-@erase "$(INTDIR)\unix.sbr"
	-@erase "$(INTDIR)\version.obj"
	-@erase "$(INTDIR)\version.sbr"
	-@erase "$(INTDIR)\vocs.obj"
	-@erase "$(INTDIR)\vocs.sbr"
	-@erase "$(INTDIR)\xception.obj"
	-@erase "$(INTDIR)\xception.sbr"
	-@erase "$(INTDIR)\yours.obj"
	-@erase "$(INTDIR)\yours.sbr"
	-@erase "$(OUTDIR)\pfe.bsc"
	-@erase "$(OUTDIR)\pfe.exe"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

# ADD BASE CPP /nologo /W3 /GX /O2 /D "WIN32" /D "NDEBUG" /D "_CONSOLE" /YX /c
# ADD CPP /nologo /W3 /GX /Ox /Ot /Ob2 /Gf /Gy /D "WIN32" /D "NDEBUG" /D "_CONSOLE" /FR /c
# SUBTRACT CPP /Oa /Og /Oi /YX /Yc /Yu
CPP_PROJ=/nologo /ML /W3 /GX /Ox /Ot /Ob2 /Gf /Gy /D "WIN32" /D "NDEBUG" /D\
 "_CONSOLE" /FR"$(INTDIR)/" /Fo"$(INTDIR)/" /c 
CPP_OBJS=.\Release/
CPP_SBRS=.\Release/
# ADD BASE RSC /l 0x407 /d "NDEBUG"
# ADD RSC /l 0x407 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
BSC32_FLAGS=/nologo /o"$(OUTDIR)/pfe.bsc" 
BSC32_SBRS= \
	"$(INTDIR)\4ed.sbr" \
	"$(INTDIR)\block.sbr" \
	"$(INTDIR)\core.sbr" \
	"$(INTDIR)\dblsub.sbr" \
	"$(INTDIR)\debug.sbr" \
	"$(INTDIR)\dictnry.sbr" \
	"$(INTDIR)\double.sbr" \
	"$(INTDIR)\facility.sbr" \
	"$(INTDIR)\file.sbr" \
	"$(INTDIR)\filesub.sbr" \
	"$(INTDIR)\floating.sbr" \
	"$(INTDIR)\forth-83.sbr" \
	"$(INTDIR)\lined.sbr" \
	"$(INTDIR)\locals.sbr" \
	"$(INTDIR)\lpf83.sbr" \
	"$(INTDIR)\main.sbr" \
	"$(INTDIR)\memory.sbr" \
	"$(INTDIR)\misc.sbr" \
	"$(INTDIR)\search.sbr" \
	"$(INTDIR)\shell.sbr" \
	"$(INTDIR)\showhelp.sbr" \
	"$(INTDIR)\signals.sbr" \
	"$(INTDIR)\string.sbr" \
	"$(INTDIR)\support.sbr" \
	"$(INTDIR)\sysdep.sbr" \
	"$(INTDIR)\term-w32.sbr" \
	"$(INTDIR)\term.sbr" \
	"$(INTDIR)\toolkit.sbr" \
	"$(INTDIR)\unix.sbr" \
	"$(INTDIR)\version.sbr" \
	"$(INTDIR)\vocs.sbr" \
	"$(INTDIR)\xception.sbr" \
	"$(INTDIR)\yours.sbr"

"$(OUTDIR)\pfe.bsc" : "$(OUTDIR)" $(BSC32_SBRS)
    $(BSC32) @<<
  $(BSC32_FLAGS) $(BSC32_SBRS)
<<

LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /machine:I386
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /machine:I386
# SUBTRACT LINK32 /pdb:none
LINK32_FLAGS=kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib\
 advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib\
 odbccp32.lib /nologo /subsystem:console /incremental:no\
 /pdb:"$(OUTDIR)/pfe.pdb" /machine:I386 /out:"$(OUTDIR)/pfe.exe" 
LINK32_OBJS= \
	"$(INTDIR)\4ed.obj" \
	"$(INTDIR)\block.obj" \
	"$(INTDIR)\core.obj" \
	"$(INTDIR)\dblsub.obj" \
	"$(INTDIR)\debug.obj" \
	"$(INTDIR)\dictnry.obj" \
	"$(INTDIR)\double.obj" \
	"$(INTDIR)\facility.obj" \
	"$(INTDIR)\file.obj" \
	"$(INTDIR)\filesub.obj" \
	"$(INTDIR)\floating.obj" \
	"$(INTDIR)\forth-83.obj" \
	"$(INTDIR)\lined.obj" \
	"$(INTDIR)\locals.obj" \
	"$(INTDIR)\lpf83.obj" \
	"$(INTDIR)\main.obj" \
	"$(INTDIR)\memory.obj" \
	"$(INTDIR)\misc.obj" \
	"$(INTDIR)\search.obj" \
	"$(INTDIR)\shell.obj" \
	"$(INTDIR)\showhelp.obj" \
	"$(INTDIR)\signals.obj" \
	"$(INTDIR)\string.obj" \
	"$(INTDIR)\support.obj" \
	"$(INTDIR)\sysdep.obj" \
	"$(INTDIR)\term-w32.obj" \
	"$(INTDIR)\term.obj" \
	"$(INTDIR)\toolkit.obj" \
	"$(INTDIR)\unix.obj" \
	"$(INTDIR)\version.obj" \
	"$(INTDIR)\vocs.obj" \
	"$(INTDIR)\xception.obj" \
	"$(INTDIR)\yours.obj"

"$(OUTDIR)\pfe.exe" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ELSEIF  "$(CFG)" == "pfe - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Target_Dir ""
OUTDIR=.\Debug
INTDIR=.\Debug

ALL : "$(OUTDIR)\pfe.exe" "$(OUTDIR)\pfe.bsc"

CLEAN : 
	-@erase "$(INTDIR)\4ed.obj"
	-@erase "$(INTDIR)\4ed.sbr"
	-@erase "$(INTDIR)\block.obj"
	-@erase "$(INTDIR)\block.sbr"
	-@erase "$(INTDIR)\core.obj"
	-@erase "$(INTDIR)\core.sbr"
	-@erase "$(INTDIR)\dblsub.obj"
	-@erase "$(INTDIR)\dblsub.sbr"
	-@erase "$(INTDIR)\debug.obj"
	-@erase "$(INTDIR)\debug.sbr"
	-@erase "$(INTDIR)\dictnry.obj"
	-@erase "$(INTDIR)\dictnry.sbr"
	-@erase "$(INTDIR)\double.obj"
	-@erase "$(INTDIR)\double.sbr"
	-@erase "$(INTDIR)\facility.obj"
	-@erase "$(INTDIR)\facility.sbr"
	-@erase "$(INTDIR)\file.obj"
	-@erase "$(INTDIR)\file.sbr"
	-@erase "$(INTDIR)\filesub.obj"
	-@erase "$(INTDIR)\filesub.sbr"
	-@erase "$(INTDIR)\floating.obj"
	-@erase "$(INTDIR)\floating.sbr"
	-@erase "$(INTDIR)\forth-83.obj"
	-@erase "$(INTDIR)\forth-83.sbr"
	-@erase "$(INTDIR)\lined.obj"
	-@erase "$(INTDIR)\lined.sbr"
	-@erase "$(INTDIR)\locals.obj"
	-@erase "$(INTDIR)\locals.sbr"
	-@erase "$(INTDIR)\lpf83.obj"
	-@erase "$(INTDIR)\lpf83.sbr"
	-@erase "$(INTDIR)\main.obj"
	-@erase "$(INTDIR)\main.sbr"
	-@erase "$(INTDIR)\memory.obj"
	-@erase "$(INTDIR)\memory.sbr"
	-@erase "$(INTDIR)\misc.obj"
	-@erase "$(INTDIR)\misc.sbr"
	-@erase "$(INTDIR)\search.obj"
	-@erase "$(INTDIR)\search.sbr"
	-@erase "$(INTDIR)\shell.obj"
	-@erase "$(INTDIR)\shell.sbr"
	-@erase "$(INTDIR)\showhelp.obj"
	-@erase "$(INTDIR)\showhelp.sbr"
	-@erase "$(INTDIR)\signals.obj"
	-@erase "$(INTDIR)\signals.sbr"
	-@erase "$(INTDIR)\string.obj"
	-@erase "$(INTDIR)\string.sbr"
	-@erase "$(INTDIR)\support.obj"
	-@erase "$(INTDIR)\support.sbr"
	-@erase "$(INTDIR)\sysdep.obj"
	-@erase "$(INTDIR)\sysdep.sbr"
	-@erase "$(INTDIR)\term-w32.obj"
	-@erase "$(INTDIR)\term-w32.sbr"
	-@erase "$(INTDIR)\term.obj"
	-@erase "$(INTDIR)\term.sbr"
	-@erase "$(INTDIR)\toolkit.obj"
	-@erase "$(INTDIR)\toolkit.sbr"
	-@erase "$(INTDIR)\unix.obj"
	-@erase "$(INTDIR)\unix.sbr"
	-@erase "$(INTDIR)\vc40.idb"
	-@erase "$(INTDIR)\vc40.pdb"
	-@erase "$(INTDIR)\version.obj"
	-@erase "$(INTDIR)\version.sbr"
	-@erase "$(INTDIR)\vocs.obj"
	-@erase "$(INTDIR)\vocs.sbr"
	-@erase "$(INTDIR)\xception.obj"
	-@erase "$(INTDIR)\xception.sbr"
	-@erase "$(INTDIR)\yours.obj"
	-@erase "$(INTDIR)\yours.sbr"
	-@erase "$(OUTDIR)\pfe.bsc"
	-@erase "$(OUTDIR)\pfe.exe"
	-@erase "$(OUTDIR)\pfe.ilk"
	-@erase "$(OUTDIR)\pfe.pdb"

"$(OUTDIR)" :
    if not exist "$(OUTDIR)/$(NULL)" mkdir "$(OUTDIR)"

# ADD BASE CPP /nologo /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_CONSOLE" /YX /c
# ADD CPP /nologo /ML /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_CONSOLE" /FR /c
# SUBTRACT CPP /YX /Yc /Yu
CPP_PROJ=/nologo /ML /W3 /Gm /GX /Zi /Od /D "WIN32" /D "_DEBUG" /D "_CONSOLE"\
 /FR"$(INTDIR)/" /Fo"$(INTDIR)/" /Fd"$(INTDIR)/" /c 
CPP_OBJS=.\Debug/
CPP_SBRS=.\Debug/
# ADD BASE RSC /l 0x407 /d "_DEBUG"
# ADD RSC /l 0x407 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
BSC32_FLAGS=/nologo /o"$(OUTDIR)/pfe.bsc" 
BSC32_SBRS= \
	"$(INTDIR)\4ed.sbr" \
	"$(INTDIR)\block.sbr" \
	"$(INTDIR)\core.sbr" \
	"$(INTDIR)\dblsub.sbr" \
	"$(INTDIR)\debug.sbr" \
	"$(INTDIR)\dictnry.sbr" \
	"$(INTDIR)\double.sbr" \
	"$(INTDIR)\facility.sbr" \
	"$(INTDIR)\file.sbr" \
	"$(INTDIR)\filesub.sbr" \
	"$(INTDIR)\floating.sbr" \
	"$(INTDIR)\forth-83.sbr" \
	"$(INTDIR)\lined.sbr" \
	"$(INTDIR)\locals.sbr" \
	"$(INTDIR)\lpf83.sbr" \
	"$(INTDIR)\main.sbr" \
	"$(INTDIR)\memory.sbr" \
	"$(INTDIR)\misc.sbr" \
	"$(INTDIR)\search.sbr" \
	"$(INTDIR)\shell.sbr" \
	"$(INTDIR)\showhelp.sbr" \
	"$(INTDIR)\signals.sbr" \
	"$(INTDIR)\string.sbr" \
	"$(INTDIR)\support.sbr" \
	"$(INTDIR)\sysdep.sbr" \
	"$(INTDIR)\term-w32.sbr" \
	"$(INTDIR)\term.sbr" \
	"$(INTDIR)\toolkit.sbr" \
	"$(INTDIR)\unix.sbr" \
	"$(INTDIR)\version.sbr" \
	"$(INTDIR)\vocs.sbr" \
	"$(INTDIR)\xception.sbr" \
	"$(INTDIR)\yours.sbr"

"$(OUTDIR)\pfe.bsc" : "$(OUTDIR)" $(BSC32_SBRS)
    $(BSC32) @<<
  $(BSC32_FLAGS) $(BSC32_SBRS)
<<

LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /debug /machine:I386
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:console /debug /machine:I386
# SUBTRACT LINK32 /pdb:none
LINK32_FLAGS=kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib\
 advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib\
 odbccp32.lib /nologo /subsystem:console /incremental:yes\
 /pdb:"$(OUTDIR)/pfe.pdb" /debug /machine:I386 /out:"$(OUTDIR)/pfe.exe" 
LINK32_OBJS= \
	"$(INTDIR)\4ed.obj" \
	"$(INTDIR)\block.obj" \
	"$(INTDIR)\core.obj" \
	"$(INTDIR)\dblsub.obj" \
	"$(INTDIR)\debug.obj" \
	"$(INTDIR)\dictnry.obj" \
	"$(INTDIR)\double.obj" \
	"$(INTDIR)\facility.obj" \
	"$(INTDIR)\file.obj" \
	"$(INTDIR)\filesub.obj" \
	"$(INTDIR)\floating.obj" \
	"$(INTDIR)\forth-83.obj" \
	"$(INTDIR)\lined.obj" \
	"$(INTDIR)\locals.obj" \
	"$(INTDIR)\lpf83.obj" \
	"$(INTDIR)\main.obj" \
	"$(INTDIR)\memory.obj" \
	"$(INTDIR)\misc.obj" \
	"$(INTDIR)\search.obj" \
	"$(INTDIR)\shell.obj" \
	"$(INTDIR)\showhelp.obj" \
	"$(INTDIR)\signals.obj" \
	"$(INTDIR)\string.obj" \
	"$(INTDIR)\support.obj" \
	"$(INTDIR)\sysdep.obj" \
	"$(INTDIR)\term-w32.obj" \
	"$(INTDIR)\term.obj" \
	"$(INTDIR)\toolkit.obj" \
	"$(INTDIR)\unix.obj" \
	"$(INTDIR)\version.obj" \
	"$(INTDIR)\vocs.obj" \
	"$(INTDIR)\xception.obj" \
	"$(INTDIR)\yours.obj"

"$(OUTDIR)\pfe.exe" : "$(OUTDIR)" $(DEF_FILE) $(LINK32_OBJS)
    $(LINK32) @<<
  $(LINK32_FLAGS) $(LINK32_OBJS)
<<

!ENDIF 

.c{$(CPP_OBJS)}.obj:
   $(CPP) $(CPP_PROJ) $<  

.cpp{$(CPP_OBJS)}.obj:
   $(CPP) $(CPP_PROJ) $<  

.cxx{$(CPP_OBJS)}.obj:
   $(CPP) $(CPP_PROJ) $<  

.c{$(CPP_SBRS)}.sbr:
   $(CPP) $(CPP_PROJ) $<  

.cpp{$(CPP_SBRS)}.sbr:
   $(CPP) $(CPP_PROJ) $<  

.cxx{$(CPP_SBRS)}.sbr:
   $(CPP) $(CPP_PROJ) $<  

################################################################################
# Begin Target

# Name "pfe - Win32 Release"
# Name "pfe - Win32 Debug"

!IF  "$(CFG)" == "pfe - Win32 Release"

!ELSEIF  "$(CFG)" == "pfe - Win32 Debug"

!ENDIF 

################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\yours.c
DEP_CPP_YOURS=\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\support.h"\
	"..\..\Src\virtual.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\yours.obj" : $(SOURCE) $(DEP_CPP_YOURS) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\yours.sbr" : $(SOURCE) $(DEP_CPP_YOURS) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\block.c
DEP_CPP_BLOCK=\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\missing.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\support.h"\
	"..\..\Src\virtual.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\block.obj" : $(SOURCE) $(DEP_CPP_BLOCK) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\block.sbr" : $(SOURCE) $(DEP_CPP_BLOCK) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\core.c
DEP_CPP_CORE_=\
	"..\..\Src\compiler.h"\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\dblsub.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\missing.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\support.h"\
	"..\..\Src\term.h"\
	"..\..\Src\virtual.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\core.obj" : $(SOURCE) $(DEP_CPP_CORE_) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\core.sbr" : $(SOURCE) $(DEP_CPP_CORE_) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\dblsub.c
DEP_CPP_DBLSU=\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\dblsub.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\virtual.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\dblsub.obj" : $(SOURCE) $(DEP_CPP_DBLSU) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\dblsub.sbr" : $(SOURCE) $(DEP_CPP_DBLSU) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\debug.c
DEP_CPP_DEBUG=\
	"..\..\Src\compiler.h"\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\missing.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\support.h"\
	"..\..\Src\term.h"\
	"..\..\Src\virtual.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\debug.obj" : $(SOURCE) $(DEP_CPP_DEBUG) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\debug.sbr" : $(SOURCE) $(DEP_CPP_DEBUG) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\dictnry.c
DEP_CPP_DICTN=\
	"..\..\Src\compiler.h"\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\lined.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\missing.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\support.h"\
	"..\..\Src\term.h"\
	"..\..\Src\virtual.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\dictnry.obj" : $(SOURCE) $(DEP_CPP_DICTN) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\dictnry.sbr" : $(SOURCE) $(DEP_CPP_DICTN) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\double.c
DEP_CPP_DOUBL=\
	"..\..\Src\compiler.h"\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\dblsub.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\support.h"\
	"..\..\Src\virtual.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\double.obj" : $(SOURCE) $(DEP_CPP_DOUBL) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\double.sbr" : $(SOURCE) $(DEP_CPP_DOUBL) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\facility.c
DEP_CPP_FACIL=\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\missing.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\support.h"\
	"..\..\Src\term.h"\
	"..\..\Src\virtual.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\facility.obj" : $(SOURCE) $(DEP_CPP_FACIL) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\facility.sbr" : $(SOURCE) $(DEP_CPP_FACIL) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\file.c
DEP_CPP_FILE_=\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\missing.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\support.h"\
	"..\..\Src\virtual.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\file.obj" : $(SOURCE) $(DEP_CPP_FILE_) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\file.sbr" : $(SOURCE) $(DEP_CPP_FILE_) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\filesub.c
DEP_CPP_FILES=\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\missing.h"\
	"..\..\Src\nonansi.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\support.h"\
	"..\..\Src\virtual.h"\
	{$(INCLUDE)}"\sys\stat.h"\
	{$(INCLUDE)}"\sys\types.h"\
	{$(INCLUDE)}"\sys\utime.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\filesub.obj" : $(SOURCE) $(DEP_CPP_FILES) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\filesub.sbr" : $(SOURCE) $(DEP_CPP_FILES) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\floating.c
DEP_CPP_FLOAT=\
	"..\..\Src\compiler.h"\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\dblsub.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\missing.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\support.h"\
	"..\..\Src\virtual.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\floating.obj" : $(SOURCE) $(DEP_CPP_FLOAT) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\floating.sbr" : $(SOURCE) $(DEP_CPP_FLOAT) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE="\C\Pfe\Src\forth-83.c"
DEP_CPP_FORTH=\
	"..\..\Src\compiler.h"\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\missing.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\support.h"\
	"..\..\Src\virtual.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\forth-83.obj" : $(SOURCE) $(DEP_CPP_FORTH) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\forth-83.sbr" : $(SOURCE) $(DEP_CPP_FORTH) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\lined.c
DEP_CPP_LINED=\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\lined.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\missing.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\support.h"\
	"..\..\Src\term.h"\
	"..\..\Src\virtual.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\lined.obj" : $(SOURCE) $(DEP_CPP_LINED) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\lined.sbr" : $(SOURCE) $(DEP_CPP_LINED) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\locals.c
DEP_CPP_LOCAL=\
	"..\..\Src\compiler.h"\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\support.h"\
	"..\..\Src\virtual.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\locals.obj" : $(SOURCE) $(DEP_CPP_LOCAL) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\locals.sbr" : $(SOURCE) $(DEP_CPP_LOCAL) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\lpf83.c
DEP_CPP_LPF83=\
	"..\..\Src\compiler.h"\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\missing.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\support.h"\
	"..\..\Src\virtual.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\lpf83.obj" : $(SOURCE) $(DEP_CPP_LPF83) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\lpf83.sbr" : $(SOURCE) $(DEP_CPP_LPF83) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\main.c
DEP_CPP_MAIN_=\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\help.h"\
	"..\..\Src\lined.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\missing.h"\
	"..\..\Src\nonansi.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\support.h"\
	"..\..\Src\term.h"\
	"..\..\Src\virtual.h"\
	{$(INCLUDE)}"\sys\stat.h"\
	{$(INCLUDE)}"\sys\types.h"\
	{$(INCLUDE)}"\sys\utime.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\main.obj" : $(SOURCE) $(DEP_CPP_MAIN_) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\main.sbr" : $(SOURCE) $(DEP_CPP_MAIN_) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\memory.c
DEP_CPP_MEMOR=\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\missing.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\virtual.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\memory.obj" : $(SOURCE) $(DEP_CPP_MEMOR) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\memory.sbr" : $(SOURCE) $(DEP_CPP_MEMOR) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\misc.c
DEP_CPP_MISC_=\
	"..\..\Src\compiler.h"\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\dblsub.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\help.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\missing.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\support.h"\
	"..\..\Src\term.h"\
	"..\..\Src\virtual.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\misc.obj" : $(SOURCE) $(DEP_CPP_MISC_) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\misc.sbr" : $(SOURCE) $(DEP_CPP_MISC_) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\search.c
DEP_CPP_SEARC=\
	"..\..\Src\compiler.h"\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\missing.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\support.h"\
	"..\..\Src\virtual.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\search.obj" : $(SOURCE) $(DEP_CPP_SEARC) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\search.sbr" : $(SOURCE) $(DEP_CPP_SEARC) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\shell.c
DEP_CPP_SHELL=\
	"..\..\Src\compiler.h"\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\missing.h"\
	"..\..\Src\nonansi.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\support.h"\
	"..\..\Src\virtual.h"\
	{$(INCLUDE)}"\sys\stat.h"\
	{$(INCLUDE)}"\sys\types.h"\
	{$(INCLUDE)}"\sys\utime.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\shell.obj" : $(SOURCE) $(DEP_CPP_SHELL) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\shell.sbr" : $(SOURCE) $(DEP_CPP_SHELL) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\showhelp.c
DEP_CPP_SHOWH=\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\help.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\missing.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\support.h"\
	"..\..\Src\virtual.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\showhelp.obj" : $(SOURCE) $(DEP_CPP_SHOWH) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\showhelp.sbr" : $(SOURCE) $(DEP_CPP_SHOWH) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\signals.c
DEP_CPP_SIGNA=\
	"..\..\Src\compiler.h"\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\missing.h"\
	"..\..\Src\nonansi.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\support.h"\
	"..\..\Src\term.h"\
	"..\..\Src\virtual.h"\
	{$(INCLUDE)}"\sys\stat.h"\
	{$(INCLUDE)}"\sys\types.h"\
	{$(INCLUDE)}"\sys\utime.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\signals.obj" : $(SOURCE) $(DEP_CPP_SIGNA) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\signals.sbr" : $(SOURCE) $(DEP_CPP_SIGNA) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\string.c
DEP_CPP_STRIN=\
	"..\..\Src\compiler.h"\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\missing.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\support.h"\
	"..\..\Src\virtual.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\string.obj" : $(SOURCE) $(DEP_CPP_STRIN) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\string.sbr" : $(SOURCE) $(DEP_CPP_STRIN) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\support.c
DEP_CPP_SUPPO=\
	"..\..\Src\compiler.h"\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\dblsub.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\help.h"\
	"..\..\Src\lined.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\missing.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\support.h"\
	"..\..\Src\term.h"\
	"..\..\Src\virtual.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\support.obj" : $(SOURCE) $(DEP_CPP_SUPPO) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\support.sbr" : $(SOURCE) $(DEP_CPP_SUPPO) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\sysdep.c
DEP_CPP_SYSDE=\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\missing.h"\
	"..\..\Src\nonansi.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\virtual.h"\
	{$(INCLUDE)}"\sys\stat.h"\
	{$(INCLUDE)}"\sys\types.h"\
	{$(INCLUDE)}"\sys\utime.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\sysdep.obj" : $(SOURCE) $(DEP_CPP_SYSDE) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\sysdep.sbr" : $(SOURCE) $(DEP_CPP_SYSDE) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\term.c
DEP_CPP_TERM_=\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\missing.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\term.h"\
	"..\..\Src\virtual.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\term.obj" : $(SOURCE) $(DEP_CPP_TERM_) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\term.sbr" : $(SOURCE) $(DEP_CPP_TERM_) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE="\C\Pfe\Src\term-w32.c"
DEP_CPP_TERM_W=\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\missing.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\term.h"\
	"..\..\Src\virtual.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\term-w32.obj" : $(SOURCE) $(DEP_CPP_TERM_W) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\term-w32.sbr" : $(SOURCE) $(DEP_CPP_TERM_W) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\toolkit.c
DEP_CPP_TOOLK=\
	"..\..\Src\compiler.h"\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\missing.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\support.h"\
	"..\..\Src\term.h"\
	"..\..\Src\virtual.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\toolkit.obj" : $(SOURCE) $(DEP_CPP_TOOLK) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\toolkit.sbr" : $(SOURCE) $(DEP_CPP_TOOLK) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\unix.c
DEP_CPP_UNIX_=\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\missing.h"\
	"..\..\Src\nonansi.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\support.h"\
	"..\..\Src\virtual.h"\
	{$(INCLUDE)}"\sys\stat.h"\
	{$(INCLUDE)}"\sys\types.h"\
	{$(INCLUDE)}"\sys\utime.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\unix.obj" : $(SOURCE) $(DEP_CPP_UNIX_) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\unix.sbr" : $(SOURCE) $(DEP_CPP_UNIX_) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\version.c
DEP_CPP_VERSI=\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\support.h"\
	"..\..\Src\virtual.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\version.obj" : $(SOURCE) $(DEP_CPP_VERSI) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\version.sbr" : $(SOURCE) $(DEP_CPP_VERSI) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\vocs.c
DEP_CPP_VOCS_=\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\support.h"\
	"..\..\Src\virtual.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\vocs.obj" : $(SOURCE) $(DEP_CPP_VOCS_) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\vocs.sbr" : $(SOURCE) $(DEP_CPP_VOCS_) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\xception.c
DEP_CPP_XCEPT=\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\missing.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\support.h"\
	"..\..\Src\virtual.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\xception.obj" : $(SOURCE) $(DEP_CPP_XCEPT) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\xception.sbr" : $(SOURCE) $(DEP_CPP_XCEPT) "$(INTDIR)"
   $(BuildCmds)

# End Source File
################################################################################
# Begin Source File

SOURCE=\C\Pfe\Src\4ed.c
DEP_CPP_4ED_C=\
	"..\..\Src\config.h"\
	"..\..\Src\const.h"\
	"..\..\Src\forth.h"\
	"..\..\Src\lined.h"\
	"..\..\Src\macros.h"\
	"..\..\Src\missing.h"\
	"..\..\Src\nonansi.h"\
	"..\..\Src\options.h"\
	"..\..\Src\preload.h"\
	"..\..\Src\support.h"\
	"..\..\Src\term.h"\
	"..\..\Src\virtual.h"\
	{$(INCLUDE)}"\sys\stat.h"\
	{$(INCLUDE)}"\sys\types.h"\
	{$(INCLUDE)}"\sys\utime.h"\
	

BuildCmds= \
	$(CPP) $(CPP_PROJ) $(SOURCE) \
	

"$(INTDIR)\4ed.obj" : $(SOURCE) $(DEP_CPP_4ED_C) "$(INTDIR)"
   $(BuildCmds)

"$(INTDIR)\4ed.sbr" : $(SOURCE) $(DEP_CPP_4ED_C) "$(INTDIR)"
   $(BuildCmds)

# End Source File
# End Target
# End Project
################################################################################
