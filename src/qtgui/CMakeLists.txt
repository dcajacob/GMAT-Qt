find_package(Qt6 6.4 REQUIRED COMPONENTS Widgets OpenGLWidgets Network)
find_package(OpenSceneGraph 3.6 REQUIRED COMPONENTS osg osgDB osgViewer osgGA osgUtil osgText)
qt6_wrap_cpp(vector_line_edit_moc VectorLineEdit.hpp)
qt6_add_resources(ground_map_data GroundMapData.qrc)
add_library(GmatQtFrontend STATIC McpBridge.cpp McpBridge.hpp
   MainWindow.cpp MainWindow.hpp MainWindowInternal.hpp
   MainWindowDocuments.cpp MainWindowExecution.cpp MainWindowResources.cpp MainWindowMission.cpp
   ${ground_map_data}
   GroundMapData.cpp GroundMapData.hpp GroundMapOverlays.cpp GroundMapOverlays.hpp
   PlacePicker.cpp PlacePicker.hpp
   SatelliteImportData.cpp SatelliteImportData.hpp SatelliteImportDialog.cpp SatelliteImportDialog.hpp
   SatelliteElementsPanel.cpp SatelliteElementsPanel.hpp
   SpaceTrackAccount.cpp SpaceTrackAccount.hpp
   SpaceTrackAccountDialog.cpp SpaceTrackAccountDialog.hpp
   VectorLineEdit.cpp VectorLineEdit.hpp ${vector_line_edit_moc}
   MatrixTableWidget.cpp MatrixTableWidget.hpp
   WorkspaceTabs.cpp WorkspaceTabs.hpp WorkspaceLayout.hpp GroundTrackLayout.hpp
   NavigationTree.cpp NavigationTree.hpp
   QtMessageReceiver.cpp QtMessageReceiver.hpp QtInterpreter.cpp QtInterpreter.hpp
   QtMatlabCallbackServer.cpp QtMatlabCallbackServer.hpp
   UserParameter.cpp UserParameter.hpp ScriptStatements.hpp
   AboutDialog.cpp AboutDialog.hpp
   HelpDialog.cpp HelpDialog.hpp
   FolderRun.cpp FolderRun.hpp FolderRunDialog.cpp FolderRunDialog.hpp
   MissionNavigation.cpp MissionNavigation.hpp
   Debugger.cpp Debugger.hpp
   WelcomeDialog.cpp WelcomeDialog.hpp
   SolarSystemPanel.cpp SolarSystemPanel.hpp
   CelestialBodyPanel.cpp CelestialBodyPanel.hpp
   PathSettings.cpp PathSettings.hpp PathSettingsDialog.cpp PathSettingsDialog.hpp
   ResourceEditor.cpp ResourceEditor.hpp ResourceEditorSections.cpp
   ResourceProperties.cpp ResourceProperties.hpp ResourcePropertyApply.cpp ResourcePropertiesInternal.hpp
   ResourceForm.cpp ResourceForm.hpp ResourceDraft.cpp ResourceDraft.hpp
   PropagatorSettings.cpp PropagatorSettings.hpp
   ResourceRename.cpp ResourceRename.hpp
   EditablePanel.cpp EditablePanel.hpp CommandEditor.cpp CommandEditor.hpp MissionModel.cpp MissionModel.hpp
   PropagationForm.cpp PropagationForm.hpp PropagationOptions.hpp
   CommandForm.cpp CommandForm.hpp
   ConditionDialog.cpp ConditionDialog.hpp
   ReportParameterDialog.cpp ReportParameterDialog.hpp
   ParameterReferences.cpp ParameterReferences.hpp BulkPropertyDialog.cpp BulkPropertyDialog.hpp
   QtSolverListener.cpp QtSolverListener.hpp
   StartupCompatibility.cpp StartupCompatibility.hpp
   ScriptCompatibility.cpp ScriptCompatibility.hpp
   BallisticsMassDialog.cpp BallisticsMassDialog.hpp
   VisualModelDialog.cpp VisualModelDialog.hpp
   AttitudeDialog.cpp AttitudeDialog.hpp
   SpacecraftOrbit.cpp SpacecraftOrbit.hpp
   AtmosphereDialog.cpp AtmosphereDialog.hpp
   GravityDialog.cpp GravityDialog.hpp
   ExternalForceDialog.cpp ExternalForceDialog.hpp
   PolyhedronDialog.cpp PolyhedronDialog.hpp
   GroundStationDialog.cpp GroundStationDialog.hpp
   RegionDialog.cpp RegionDialog.hpp
   CustomFovDialog.cpp CustomFovDialog.hpp CustomFovProperties.cpp CustomFovProperties.hpp
   QtScriptInterpreter.cpp QtScriptInterpreter.hpp
   FunctionValidation.cpp FunctionValidation.hpp
   EventLocatorDialog.cpp EventLocatorDialog.hpp
   XYPlotDialog.cpp XYPlotDialog.hpp
   GroundTrackDialog.cpp GroundTrackDialog.hpp
   OrbitViewDialog.cpp OrbitViewDialog.hpp
   OrbitObjectDrawingDialog.cpp OrbitObjectDrawingDialog.hpp
   OrbitSensorMaskDialog.cpp OrbitSensorMaskDialog.hpp
   OrbitStarOptionsDialog.cpp OrbitStarOptionsDialog.hpp
   OrbitPlaybackOptionsDialog.cpp OrbitPlaybackOptionsDialog.hpp
   PlotEpochPlayback.hpp PlotSimulationClock.hpp
   ThrusterDialog.cpp ThrusterDialog.hpp
   BurnDialog.cpp BurnDialog.hpp
   EphemerisDialog.cpp EphemerisDialog.hpp
   DynamicDataDialog.cpp DynamicDataDialog.hpp
   TrackingConfigDialog.cpp TrackingConfigDialog.hpp
   EpochIntervalDialog.cpp EpochIntervalDialog.hpp
   ScriptEventDialog.cpp ScriptEventDialog.hpp
   ScriptEditor.cpp ScriptEditor.hpp ScriptDocument.cpp ScriptDocument.hpp
   FunctionFileDialog.cpp FunctionFileDialog.hpp
   InspectionDialog.cpp InspectionDialog.hpp
   FindReplaceDialog.cpp FindReplaceDialog.hpp
   ReportViewer.cpp ReportViewer.hpp
   FileComparison.cpp FileComparison.hpp ComparisonPanel.cpp ComparisonPanel.hpp
   PropagationStopsDialog.cpp PropagationStopsDialog.hpp
   PropagationGroupsDialog.cpp PropagationGroupsDialog.hpp
   PropagationColorDialog.cpp PropagationColorDialog.hpp
   OrbitRenderer.cpp OrbitRenderer.hpp OrbitVectors.hpp OrbitSensorMasks.hpp
   PovModel.cpp PovModel.hpp PovModelLoad.hpp PovModelInternal.hpp
   PovModelLexer.cpp PovModelParser.cpp PovModelObjects.cpp
   OrbitCamera.hpp SegmentArc.hpp
   StarCatalog.cpp StarCatalog.hpp OrbitStars.hpp
   PlotPlaybackControls.cpp PlotPlaybackControls.hpp
   PlotModel.cpp PlotModel.hpp PlotWidget.cpp PlotWidget.hpp PlotCanvas.cpp PlotIcons.hpp
   QtPlotReceiver.cpp QtPlotReceiver.hpp QtPlotReceiver2D.cpp)
target_link_libraries(GmatQtFrontend PUBLIC Qt6::Widgets Qt6::OpenGLWidgets GmatBase GmatUtil ${OPENSCENEGRAPH_LIBRARIES})
target_link_libraries(GmatQtFrontend PUBLIC Qt6::Network)
if(WIN32)
   target_link_libraries(GmatQtFrontend PRIVATE advapi32)
elseif(APPLE)
   target_link_libraries(GmatQtFrontend PRIVATE "-framework Security" "-framework CoreFoundation")
endif()
target_include_directories(GmatQtFrontend PUBLIC ${OPENSCENEGRAPH_INCLUDE_DIRS})
get_filename_component(qt_osg_library_dir "${OSG_LIBRARY_RELEASE}" DIRECTORY)
target_compile_definitions(GmatQtFrontend PRIVATE
   GMAT_QT_OSG_PLUGIN_DIR="${qt_osg_library_dir}/osgPlugins-${OPENSCENEGRAPH_VERSION}")
target_include_directories(GmatQtFrontend PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
if(WIN32)
   # Engine headers expose Windows headers; retain the C++ min/max functions.
   # Import GMAT DLL data as well as functions through the existing API macros.
   target_compile_definitions(GmatQtFrontend PUBLIC NOMINMAX _DYNAMICLINK)
endif()

function(add_gmat_tutorial_probe)
   find_package(Qt6 6.4 REQUIRED COMPONENTS Test)
   add_executable(GmatQtTutorialProbe tests/TutorialGuiProbe.cpp tests/TutorialQtTestDriver.cpp)
   target_link_libraries(GmatQtTutorialProbe PRIVATE GmatQtFrontend Qt6::Test)
   add_executable(GmatQtTutorialDriverTests tests/TutorialQtTestDriverTests.cpp tests/TutorialQtTestDriver.cpp)
   target_link_libraries(GmatQtTutorialDriverTests PRIVATE Qt6::Widgets Qt6::Test)
   add_dependencies(GmatQtTutorialProbe GmatQtTutorialDriverTests)
endfunction()

if(GMAT_QT_TUTORIAL_ONLY)
   add_gmat_tutorial_probe()
   return()
endif()

add_executable(GmatQt main.cpp)
find_package(Python3 QUIET COMPONENTS Interpreter)
if(Python3_Interpreter_FOUND)
   # Explicit, like runtime deployment: compiling the GUI does not require Java.
   # The documentation Makefile uses the repository's bundled DocBook tools.
   add_custom_target(build-qt-help
      COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/BuildHelp.py
      COMMENT "Building and installing the offline GMAT user guide" USES_TERMINAL VERBATIM)
endif()
target_link_libraries(GmatQt PRIVATE GmatQtFrontend)
_SETOUTPUTDIRECTORY(GmatQt bin)
set_target_properties(GmatQt PROPERTIES DEBUG_POSTFIX ${CMAKE_DEBUG_POSTFIX})
if(WIN32 AND TARGET Qt6::windeployqt)
   # Keep deployment explicit: normal builds do not copy a Qt installation.
   # GMAT's non-Qt dependencies and the MSVC redistributable remain prerequisites.
   add_custom_target(deploy-qt
      COMMAND Qt6::windeployqt
         $<IF:$<CONFIG:Debug>,--debug,--release>
         --no-compiler-runtime --no-translations
         "$<TARGET_FILE:GmatQt>"
      DEPENDS GmatQt
      COMMENT "Deploying Qt runtime libraries and plugins beside GmatQt"
      USES_TERMINAL VERBATIM)
endif()
if(APPLE)
   set_target_properties(GmatQt PROPERTIES INSTALL_RPATH "@loader_path/../Frameworks")
   install(TARGETS GmatQt DESTINATION ${GMAT_MAC_APPBUNDLE_PATH}/MacOS)
else()
   set_target_properties(GmatQt PROPERTIES INSTALL_RPATH "$ORIGIN")
   install(TARGETS GmatQt DESTINATION bin)
endif()

include(${CMAKE_CURRENT_SOURCE_DIR}/tests/Tests.cmake)
