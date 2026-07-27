@echo off
REM WintersGenerateProjects - regenerate vcxproj source item lists + .vcxproj.filters from the physical tree.
REM Made a new source file? Run this once and registration is done (mini UE GenerateProjectFiles).
REM Policy/gates: .md/plan/2026-07-25_GENERATE_PROJECTS_PLAN.md  |  pass --check to verify only.
setlocal
pushd "%~dp0"
python "Tools\BuildSystem\generate_projects.py" %*
set EXITCODE=%errorlevel%
popd
exit /b %EXITCODE%
