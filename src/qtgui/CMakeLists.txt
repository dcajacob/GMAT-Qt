find_package(Qt6 6.4 REQUIRED COMPONENTS Widgets OpenGLWidgets Network)
find_package(OpenSceneGraph 3.6 REQUIRED COMPONENTS osg osgDB osgViewer osgGA osgUtil osgText)
qt6_wrap_cpp(vector_line_edit_moc VectorLineEdit.hpp)
qt6_add_resources(ground_map_data GroundMapData.qrc)
add_library(GmatQtFrontend STATIC McpBridge.cpp McpBridge.hpp MainWindow.cpp MainWindow.hpp MainWindowDocuments.cpp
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
   ResourceEditor.cpp ResourceEditor.hpp ResourceProperties.cpp ResourceProperties.hpp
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
   PovModel.cpp PovModel.hpp PovModelLoad.hpp
   OrbitCamera.hpp SegmentArc.hpp
   StarCatalog.cpp StarCatalog.hpp OrbitStars.hpp
   PlotPlaybackControls.cpp PlotPlaybackControls.hpp
   PlotModel.cpp PlotModel.hpp PlotWidget.cpp PlotWidget.hpp PlotIcons.hpp QtPlotReceiver.cpp QtPlotReceiver.hpp)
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

if(GMAT_QT_BUILD_TESTS)
   add_executable(GmatQtFunctionGlobalStoreLifetimeTests tests/FunctionGlobalStoreLifetimeTests.cpp)
   target_link_libraries(GmatQtFunctionGlobalStoreLifetimeTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtFunctionGlobalStoreLifetimeTests GmatQt)
   add_executable(GmatQtFunctionCommandPolicyTests tests/FunctionCommandPolicyTests.cpp)
   target_link_libraries(GmatQtFunctionCommandPolicyTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtFunctionCommandPolicyTests GmatQt)
   add_executable(GmatQtImplementationVerificationTests tests/ImplementationVerificationTests.cpp)
   target_link_libraries(GmatQtImplementationVerificationTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtImplementationVerificationTests GmatQt)
   add_executable(GmatQtRemainingImplementationVerificationTests tests/RemainingImplementationVerificationTests.cpp)
   target_link_libraries(GmatQtRemainingImplementationVerificationTests PRIVATE GmatQtFrontend)
   target_compile_definitions(GmatQtRemainingImplementationVerificationTests PRIVATE
      GMAT_REMAINING_VERIFICATION_FIXTURES="${CMAKE_CURRENT_SOURCE_DIR}/tests")
   add_dependencies(GmatQtRemainingImplementationVerificationTests GmatQt)
   add_executable(GmatQtInterpolationSufficiencyTests tests/InterpolationSufficiencyTests.cpp)
   target_link_libraries(GmatQtInterpolationSufficiencyTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtInterpolationSufficiencyTests GmatQt)
   add_executable(GmatQtInterpolationPolicyGuiTests tests/InterpolationPolicyGuiTests.cpp)
   target_link_libraries(GmatQtInterpolationPolicyGuiTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtInterpolationPolicyGuiTests GmatQt)
   add_executable(GmatQtUserBodyOrbitTests tests/UserBodyOrbitTests.cpp)
   target_link_libraries(GmatQtUserBodyOrbitTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtUserBodyOrbitTests GmatQt)
   add_executable(GmatQtPlotPlaybackRedrawTests tests/PlotPlaybackRedrawTests.cpp)
   target_link_libraries(GmatQtPlotPlaybackRedrawTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtPlotPlaybackRedrawTests GmatQt)
   add_executable(GmatQtBulirschFloorAcceptanceTests tests/BulirschFloorAcceptanceTests.cpp)
   target_link_libraries(GmatQtBulirschFloorAcceptanceTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtBulirschFloorAcceptanceTests GmatQt)
   add_executable(GmatQtEventBrentEclipseTests tests/EventBrentEclipseTests.cpp)
   target_link_libraries(GmatQtEventBrentEclipseTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtEventBrentEclipseTests GmatQt)
   add_executable(GmatQtEventBrentContactTests tests/EventBrentContactTests.cpp)
   target_link_libraries(GmatQtEventBrentContactTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtEventBrentContactTests GmatQt)
   add_executable(GmatQtEventRootScalarPolicyTests tests/EventRootScalarPolicyTests.cpp)
   target_link_libraries(GmatQtEventRootScalarPolicyTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtEventRootScalarPolicyTests GmatQt)
   add_executable(GmatQtEventBrentAuxiliaryTests tests/EventBrentAuxiliaryTests.cpp)
   target_link_libraries(GmatQtEventBrentAuxiliaryTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtEventBrentAuxiliaryTests GmatQt)
   add_executable(GmatQtSpkOriginAcceptanceTests tests/SpkOriginAcceptanceTests.cpp)
   target_link_libraries(GmatQtSpkOriginAcceptanceTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtSpkOriginAcceptanceTests GmatQt)
   add_executable(GmatQtSaveFilenameAcceptanceTests tests/SaveFilenameAcceptanceTests.cpp)
   target_link_libraries(GmatQtSaveFilenameAcceptanceTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtSaveFilenameAcceptanceTests GmatQt)
   add_executable(GmatQtNasaAttitudeDeclaredFrameTests tests/NasaAttitudeDeclaredFrameTests.cpp)
   target_link_libraries(GmatQtNasaAttitudeDeclaredFrameTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaAttitudeDeclaredFrameTests GmatQt)
   add_executable(GmatQtNasaInertialDefinitionTests tests/NasaInertialDefinitionTests.cpp)
   target_link_libraries(GmatQtNasaInertialDefinitionTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaInertialDefinitionTests GmatQt)
   add_executable(GmatQtNasaFrameStateDefinitionTests tests/NasaFrameStateDefinitionTests.cpp)
   target_link_libraries(GmatQtNasaFrameStateDefinitionTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFrameStateDefinitionTests GmatQt)
   add_executable(GmatQtNasaNamedFrameConsumerTests tests/NasaNamedFrameConsumerTests.cpp)
   target_link_libraries(GmatQtNasaNamedFrameConsumerTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaNamedFrameConsumerTests GmatQt)
   add_executable(GmatQtNasaCentralBodyPropagationTests tests/NasaCentralBodyPropagationTests.cpp)
   target_link_libraries(GmatQtNasaCentralBodyPropagationTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaCentralBodyPropagationTests GmatQt)
   add_executable(GmatQtNasaMinimizeScalarTests tests/NasaMinimizeScalarTests.cpp)
   target_link_libraries(GmatQtNasaMinimizeScalarTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaMinimizeScalarTests GmatQt)
   add_executable(GmatQtNasaConstraintScalarTests tests/NasaConstraintScalarTests.cpp)
   target_link_libraries(GmatQtNasaConstraintScalarTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaConstraintScalarTests GmatQt)
   add_executable(GmatNasaScalarFamilyInventory tests/NasaScalarFamilyInventory.cpp)
   target_link_libraries(GmatNasaScalarFamilyInventory PRIVATE Qt6::Core GmatBase GmatUtil)
   add_executable(GmatNavigationHistorySelectionTests tests/NavigationHistorySelectionTests.cpp)
   target_include_directories(GmatNavigationHistorySelectionTests PRIVATE
      $<TARGET_PROPERTY:EKF,INCLUDE_DIRECTORIES> $<TARGET_PROPERTY:GmatEstimation,INCLUDE_DIRECTORIES>)
   target_link_libraries(GmatNavigationHistorySelectionTests PRIVATE GmatQtFrontend EKF GmatEstimation)
   add_executable(GmatQtNasaCommandSolverParentOperationTests tests/NasaCommandSolverParentOperationTests.cpp)
   target_link_libraries(GmatQtNasaCommandSolverParentOperationTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaCommandSolverParentOperationTests GmatQt)
   add_executable(GmatQtMatlabCommandOperationTests tests/MatlabCommandOperationTests.cpp)
   target_link_libraries(GmatQtMatlabCommandOperationTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtMatlabCommandOperationTests GmatQt)
   add_executable(GmatQtMissionCreationPositionTests tests/MissionCreationPositionTests.cpp)
   target_link_libraries(GmatQtMissionCreationPositionTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtMissionCreationPositionTests GmatQt)
   add_executable(GmatQtFormationCloneScopeTests tests/FormationCloneScopeTests.cpp)
   target_link_libraries(GmatQtFormationCloneScopeTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtFormationCloneScopeTests GmatQt)
   add_executable(GmatQtNasaCommandPrepareRestrictionTests tests/NasaCommandPrepareRestrictionTests.cpp)
   target_link_libraries(GmatQtNasaCommandPrepareRestrictionTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaCommandPrepareRestrictionTests GmatQt)
   add_executable(GmatQtNasaCommandPrepareProtectedOperationTests tests/NasaCommandPrepareProtectedOperationTests.cpp)
   target_link_libraries(GmatQtNasaCommandPrepareProtectedOperationTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaCommandPrepareProtectedOperationTests GmatQt)
   add_executable(GmatQtNasaCommandPrepareOperationTests tests/NasaCommandPrepareOperationTests.cpp)
   target_link_libraries(GmatQtNasaCommandPrepareOperationTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaCommandPrepareOperationTests GmatQt)
   add_executable(GmatQtNasaCommandHiddenDispositionTests tests/NasaCommandHiddenDispositionTests.cpp)
   target_link_libraries(GmatQtNasaCommandHiddenDispositionTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaCommandHiddenDispositionTests GmatQt)
   add_executable(GmatQtNasaCommandStructuralOperationTests tests/NasaCommandStructuralOperationTests.cpp)
   target_link_libraries(GmatQtNasaCommandStructuralOperationTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaCommandStructuralOperationTests GmatQt)
   add_executable(GmatQtNasaCommandAliasOperationTests tests/NasaCommandAliasOperationTests.cpp)
   target_link_libraries(GmatQtNasaCommandAliasOperationTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaCommandAliasOperationTests GmatQt)
   add_executable(GmatQtNasaCommandControlOperationTests tests/NasaCommandControlOperationTests.cpp)
   target_link_libraries(GmatQtNasaCommandControlOperationTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaCommandControlOperationTests GmatQt)
   add_executable(GmatQtNasaCommandOutputOperationTests tests/NasaCommandOutputOperationTests.cpp)
   target_link_libraries(GmatQtNasaCommandOutputOperationTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaCommandOutputOperationTests GmatQt)
   add_executable(GmatQtNasaCommandNavigationOperationTests tests/NasaCommandNavigationOperationTests.cpp)
   target_link_libraries(GmatQtNasaCommandNavigationOperationTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaCommandNavigationOperationTests GmatQt)
   add_executable(GmatQtNasaCommandBackendOperationTests tests/NasaCommandBackendOperationTests.cpp)
   target_link_libraries(GmatQtNasaCommandBackendOperationTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaCommandBackendOperationTests GmatQt)
   add_executable(GmatQtNasaCommandOperationExtensionTests tests/NasaCommandOperationExtensionTests.cpp)
   target_link_libraries(GmatQtNasaCommandOperationExtensionTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaCommandOperationExtensionTests GmatQt)
   add_executable(GmatQtNasaCommandLifecycleTests tests/NasaCommandLifecycleTests.cpp)
   target_link_libraries(GmatQtNasaCommandLifecycleTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaCommandLifecycleTests GmatQt)
   add_executable(GmatQtNasaResourceLifecycleTests tests/NasaResourceLifecycleTests.cpp)
   target_link_libraries(GmatQtNasaResourceLifecycleTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaResourceLifecycleTests GmatQt)
   add_executable(GmatQtNasaBallisticsTests tests/NasaBallisticsTests.cpp)
   target_link_libraries(GmatQtNasaBallisticsTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaBallisticsTests GmatQt)
   add_executable(GmatQtNasaErrorControlTests tests/NasaErrorControlTests.cpp)
   target_link_libraries(GmatQtNasaErrorControlTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaErrorControlTests GmatQt)
   add_executable(GmatQtNasaForceModelWindowTests tests/NasaForceModelWindowTests.cpp)
   target_link_libraries(GmatQtNasaForceModelWindowTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaForceModelWindowTests GmatQt)
   add_executable(GmatQtNasaForceModelTransactionsTests tests/NasaForceModelTransactionsTests.cpp)
   target_link_libraries(GmatQtNasaForceModelTransactionsTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaForceModelTransactionsTests GmatQt)
   add_executable(GmatQtNasaForceModelCloneTests tests/NasaForceModelCloneTests.cpp)
   target_link_libraries(GmatQtNasaForceModelCloneTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaForceModelCloneTests GmatQt)
   add_executable(GmatQtNasaGravityValidationTests tests/NasaGravityValidationTests.cpp)
   target_link_libraries(GmatQtNasaGravityValidationTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaGravityValidationTests GmatQt)
   add_executable(GmatQtNasaGravityDialogTests tests/NasaGravityDialogTests.cpp)
   target_link_libraries(GmatQtNasaGravityDialogTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaGravityDialogTests GmatQt)
   add_executable(GmatQtNasaUserGravityTests tests/NasaUserGravityTests.cpp)
   target_link_libraries(GmatQtNasaUserGravityTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaUserGravityTests GmatQt)
   add_executable(GmatQtNasaStateTransitionTests tests/NasaStateTransitionTests.cpp)
   target_link_libraries(GmatQtNasaStateTransitionTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaStateTransitionTests GmatQt)
   add_executable(GmatQtNasaStationCoordinateTests tests/NasaStationCoordinateTests.cpp)
   target_link_libraries(GmatQtNasaStationCoordinateTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaStationCoordinateTests GmatQt)
   add_executable(GmatQtNasaCalculatedStateTests tests/NasaCalculatedStateTests.cpp)
   target_link_libraries(GmatQtNasaCalculatedStateTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaCalculatedStateTests GmatQt)
   add_executable(GmatQtNasaDifferentialTests tests/NasaDifferentialTests.cpp)
   target_link_libraries(GmatQtNasaDifferentialTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaDifferentialTests GmatQt)
   add_executable(GmatQtUnicodeFileNameTests tests/UnicodeFileNameTests.cpp)
   add_executable(GmatQtNasaSpkTests tests/NasaSpkTests.cpp)
   add_executable(GmatQtSpkEpochOracle tests/SpkEpochOracle.cpp)
   target_include_directories(GmatQtSpkEpochOracle PRIVATE "${CSPICE_DIR}/include")
   target_link_libraries(GmatQtSpkEpochOracle PRIVATE Qt6::Core optimized ${CSPICE_LIB} debug ${CSPICE_LIB_DEBUG})
   add_executable(GmatQtNasaSpkEpochExecutionTests tests/NasaSpkEpochExecutionTests.cpp)
   target_link_libraries(GmatQtNasaSpkEpochExecutionTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaSpkEpochExecutionTests GmatQt)
   add_executable(GmatQtLeapSecondInputTests tests/LeapSecondInputTests.cpp)
   target_include_directories(GmatQtLeapSecondInputTests PRIVATE "${CSPICE_DIR}/include")
   target_link_libraries(GmatQtLeapSecondInputTests PRIVATE GmatUtil Qt6::Widgets optimized ${CSPICE_LIB} debug ${CSPICE_LIB_DEBUG})
   add_executable(GmatQtLeapSecondStateTests tests/LeapSecondStateTests.cpp)
   target_include_directories(GmatQtLeapSecondStateTests PRIVATE "${CSPICE_DIR}/include")
   target_link_libraries(GmatQtLeapSecondStateTests PRIVATE GmatUtil Qt6::Widgets optimized ${CSPICE_LIB} debug ${CSPICE_LIB_DEBUG})
   add_executable(GmatQtNasaSpkDraftTests tests/NasaSpkDraftTests.cpp)
   add_executable(GmatQtNasaSpkKernelTests tests/NasaSpkKernelTests.cpp)
   add_executable(GmatQtNasaSpkGroupsTests tests/NasaSpkGroupsTests.cpp)
   add_executable(GmatQtNasaPropagationModifierTests tests/NasaPropagationModifierTests.cpp)
   add_executable(GmatQtNasaBodyKernelTests tests/NasaBodyKernelTests.cpp)
   add_executable(GmatQtNasaBodyOrientationTests tests/NasaBodyOrientationTests.cpp)
   add_executable(GmatQtNasaBodySpiceRotationTests tests/NasaBodySpiceRotationTests.cpp)
   add_executable(GmatEopDailyKnotTests tests/EopDailyKnotTests.cpp)
   target_link_libraries(GmatEopDailyKnotTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtNasaDefaultBodyOrientationTests tests/NasaDefaultBodyOrientationTests.cpp)
   target_link_libraries(GmatQtNasaDefaultBodyOrientationTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaDefaultBodyOrientationTests GmatQt)
   add_executable(GmatQtNasaEarthFk5Tests tests/NasaEarthFk5Tests.cpp)
   target_link_libraries(GmatQtNasaEarthFk5Tests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaEarthFk5Tests GmatQt)
   add_executable(GmatQtNasaLunarOrientationTests tests/NasaLunarOrientationTests.cpp)
   target_link_libraries(GmatQtNasaLunarOrientationTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaLunarOrientationTests GmatQt)
   add_executable(GmatQtNasaOrbitDefinitionTests tests/NasaOrbitDefinitionTests.cpp)
   target_link_libraries(GmatQtNasaOrbitDefinitionTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaOrbitDefinitionTests GmatQt)
   add_executable(GmatQtBrouwerFrameDefinitionTests tests/BrouwerFrameDefinitionTests.cpp)
   target_link_libraries(GmatQtBrouwerFrameDefinitionTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtBrouwerFrameDefinitionTests GmatQt)
   add_executable(GmatQtBrouwerTransportObservationTests tests/BrouwerTransportObservationTests.cpp)
   target_link_libraries(GmatQtBrouwerTransportObservationTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtBrouwerTransportObservationTests GmatQt)
   add_executable(GmatQtBrouwerTransportTests tests/BrouwerTransportTests.cpp)
   target_link_libraries(GmatQtBrouwerTransportTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtBrouwerTransportTests GmatQt)
   add_executable(GmatQtBrouwerFrameContractTests tests/BrouwerFrameContractTests.cpp)
   target_link_libraries(GmatQtBrouwerFrameContractTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtBrouwerFrameContractTests GmatQt)
   add_executable(GmatQtSolverBackendCommandTests tests/SolverBackendCommandTests.cpp)
   target_link_libraries(GmatQtSolverBackendCommandTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtSolverBackendCommandTests GmatQt)
   add_executable(GmatQtSolverCkOutputTests tests/SolverCkOutputTests.cpp)
   target_include_directories(GmatQtSolverCkOutputTests PRIVATE "${CSPICE_DIR}/include")
   target_link_libraries(GmatQtSolverCkOutputTests PRIVATE GmatQtFrontend optimized ${CSPICE_LIB} debug ${CSPICE_LIB_DEBUG})
   add_dependencies(GmatQtSolverCkOutputTests GmatQt)
   add_executable(GmatQtEstimatorCkObservationTests tests/EstimatorCkObservationTests.cpp)
   target_include_directories(GmatQtEstimatorCkObservationTests PRIVATE "${CSPICE_DIR}/include" $<TARGET_PROPERTY:GmatEstimation,INCLUDE_DIRECTORIES>)
   target_link_libraries(GmatQtEstimatorCkObservationTests PRIVATE GmatQtFrontend GmatEstimation optimized ${CSPICE_LIB} debug ${CSPICE_LIB_DEBUG})
   add_dependencies(GmatQtEstimatorCkObservationTests GmatQt)
   add_executable(GmatQtDimensionlessInputUnitTests tests/DimensionlessInputUnitTests.cpp)
   target_link_libraries(GmatQtDimensionlessInputUnitTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtDimensionlessInputUnitTests GmatQt)
   add_executable(GmatQtElectricCoefficientUnitTests tests/ElectricCoefficientUnitTests.cpp)
   target_link_libraries(GmatQtElectricCoefficientUnitTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtElectricCoefficientUnitTests GmatQt)
   add_executable(GmatQtSharedSubscriberScalarBindingTests tests/SharedSubscriberScalarBindingTests.cpp)
   target_link_libraries(GmatQtSharedSubscriberScalarBindingTests PRIVATE GmatBase GmatUtil Qt6::Widgets)
   add_dependencies(GmatQtSharedSubscriberScalarBindingTests GmatQt)
   add_executable(GmatQtFunctionCommandMatrixTests tests/FunctionCommandMatrixTests.cpp)
   target_link_libraries(GmatQtFunctionCommandMatrixTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtFunctionCommandMatrixTests GmatQt)
   add_executable(GmatQtEnclosingSolverCommandTests tests/EnclosingSolverCommandTests.cpp)
   target_link_libraries(GmatQtEnclosingSolverCommandTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtEnclosingSolverCommandTests GmatQt)
   add_executable(GmatQtInitialGuessPlotTests tests/InitialGuessPlotTests.cpp)
   target_link_libraries(GmatQtInitialGuessPlotTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtInitialGuessPlotTests GmatQt)
   add_executable(GmatQtNasaBrouwerOriginTests tests/NasaBrouwerOriginTests.cpp)
   target_link_libraries(GmatQtNasaBrouwerOriginTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaBrouwerOriginTests GmatQt)
   add_executable(GmatQtNasaBrouwerSourceParityTests tests/NasaBrouwerSourceParityTests.cpp)
   target_link_libraries(GmatQtNasaBrouwerSourceParityTests PRIVATE GmatUtil Qt6::Widgets)
   add_dependencies(GmatQtNasaBrouwerSourceParityTests GmatQt)
   add_executable(GmatQtNasaBrouwerCriticalRotationTests tests/NasaBrouwerCriticalRotationTests.cpp)
   target_link_libraries(GmatQtNasaBrouwerCriticalRotationTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaBrouwerCriticalRotationTests GmatQt)
   add_executable(GmatBrouwerRotationCovarianceTests tests/BrouwerRotationCovarianceTests.cpp)
   target_link_libraries(GmatBrouwerRotationCovarianceTests PRIVATE GmatUtil)
   add_test(NAME QtAcceptance.BrouwerRotationCovariance COMMAND GmatBrouwerRotationCovarianceTests)
   set_tests_properties(QtAcceptance.BrouwerRotationCovariance PROPERTIES LABELS "native-math;qt-nasa" TIMEOUT 30)
   add_executable(GmatNasaDirectOrbitConversionTests tests/NasaDirectOrbitConversionTests.cpp)
   target_link_libraries(GmatNasaDirectOrbitConversionTests PRIVATE GmatUtil Qt6::Core)
   add_test(NAME QtAcceptance.NasaDirectOrbitConversion
      COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunDirectOrbitConversionAcceptance.py"
      --repo "${PROJECT_SOURCE_DIR}" --executable "$<TARGET_FILE:GmatNasaDirectOrbitConversionTests>"
      --output-root "${CMAKE_BINARY_DIR}/direct-conversion-acceptance")
   set_tests_properties(QtAcceptance.NasaDirectOrbitConversion PROPERTIES LABELS "native-math;qt-nasa-known-gap" TIMEOUT 90)
   add_executable(GmatQtScalarInclinationTests tests/ScalarInclinationTests.cpp)
   target_link_libraries(GmatQtScalarInclinationTests PRIVATE GmatUtil Qt6::Widgets)
   add_dependencies(GmatQtScalarInclinationTests GmatQt)
   add_executable(GmatQtScalarAnglesTests tests/ScalarAnglesTests.cpp)
   target_link_libraries(GmatQtScalarAnglesTests PRIVATE GmatUtil Qt6::Widgets)
   add_dependencies(GmatQtScalarAnglesTests GmatQt)
   add_executable(GmatQtScalarAnomalyTests tests/ScalarAnomalyTests.cpp)
   target_link_libraries(GmatQtScalarAnomalyTests PRIVATE GmatUtil Qt6::Widgets)
   add_dependencies(GmatQtScalarAnomalyTests GmatQt)
   add_executable(GmatQtNasaPlanetodeticTests tests/NasaPlanetodeticTests.cpp)
   target_link_libraries(GmatQtNasaPlanetodeticTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaPlanetodeticTests GmatQt)
   add_executable(GmatQtNasaAsymptoteEllipticTests tests/NasaAsymptoteEllipticTests.cpp)
   target_link_libraries(GmatQtNasaAsymptoteEllipticTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaAsymptoteEllipticTests GmatQt)
   add_executable(GmatQtNasaOrbitConversionTests tests/NasaOrbitConversionTests.cpp)
   target_link_libraries(GmatQtNasaOrbitConversionTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaOrbitConversionTests GmatQt)
   add_executable(GmatQtNasaOrbitExtendedConversionTests tests/NasaOrbitExtendedConversionTests.cpp)
   add_executable(GmatQtPolynomialArrayUnitTests tests/PolynomialArrayUnitTests.cpp)
   target_link_libraries(GmatQtPolynomialArrayUnitTests PRIVATE GmatQtFrontend Qt6::Test)
   add_executable(GmatQtErrorModelUnitTests tests/ErrorModelUnitTests.cpp)
   target_link_libraries(GmatQtErrorModelUnitTests PRIVATE GmatQtFrontend Qt6::Test)
   add_executable(GmatQtGeometryArrayUnitTests tests/GeometryArrayUnitTests.cpp)
   target_link_libraries(GmatQtGeometryArrayUnitTests PRIVATE GmatQtFrontend Qt6::Test)
   add_executable(GmatQtCovarianceUnitDisplayTests tests/CovarianceUnitDisplayTests.cpp)
   target_link_libraries(GmatQtCovarianceUnitDisplayTests PRIVATE GmatQtFrontend Qt6::Test)
   add_executable(GmatQtCommandUnitDisplayTests tests/CommandUnitDisplayTests.cpp)
   target_link_libraries(GmatQtCommandUnitDisplayTests PRIVATE GmatQtFrontend Qt6::Test)
   add_executable(GmatQtAncillaryUnitDisplayTests tests/AncillaryUnitDisplayTests.cpp)
   target_link_libraries(GmatQtAncillaryUnitDisplayTests PRIVATE GmatQtFrontend Qt6::Test)
   add_executable(GmatQtPickerUnitDisplayTests tests/PickerUnitDisplayTests.cpp)
   target_link_libraries(GmatQtPickerUnitDisplayTests PRIVATE GmatQtFrontend Qt6::Test)
   add_executable(GmatQtDataDisplayUnitTests tests/DataDisplayUnitTests.cpp)
   target_link_libraries(GmatQtDataDisplayUnitTests PRIVATE GmatQtFrontend Qt6::Test)
   add_executable(GmatQtDisplayOptionsUnitTests tests/DisplayOptionsUnitTests.cpp)
   target_link_libraries(GmatQtDisplayOptionsUnitTests PRIVATE GmatQtFrontend Qt6::Test)
   add_executable(GmatQtEpochUnitTransitionTests tests/EpochUnitTransitionTests.cpp)
   target_link_libraries(GmatQtEpochUnitTransitionTests PRIVATE GmatQtFrontend Qt6::Test)
   add_executable(GmatQtFunctionArgumentUnitTests tests/FunctionArgumentUnitTests.cpp)
   target_link_libraries(GmatQtFunctionArgumentUnitTests PRIVATE GmatQtFrontend Qt6::Test)
   add_executable(GmatQtOrbitCameraUnitTests tests/OrbitCameraUnitTests.cpp)
   target_link_libraries(GmatQtOrbitCameraUnitTests PRIVATE GmatQtFrontend Qt6::Test)
   add_executable(GmatQtNestedPhysicalUnitTests tests/NestedPhysicalUnitTests.cpp)
   target_link_libraries(GmatQtNestedPhysicalUnitTests PRIVATE GmatQtFrontend Qt6::Test)
   target_link_libraries(GmatQtNasaOrbitExtendedConversionTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaOrbitExtendedConversionTests GmatQt)
   add_executable(GmatQtNasaPlanetodeticConversionTests tests/NasaPlanetodeticConversionTests.cpp)
   target_link_libraries(GmatQtNasaPlanetodeticConversionTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaPlanetodeticConversionTests GmatQt)
   add_executable(GmatQtNasaOrbitHyperbolicConversionTests tests/NasaOrbitHyperbolicConversionTests.cpp)
   target_link_libraries(GmatQtNasaOrbitHyperbolicConversionTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaOrbitHyperbolicConversionTests GmatQt)
   add_executable(GmatQtNasaEpochDefinitionTests tests/NasaEpochDefinitionTests.cpp)
   target_link_libraries(GmatQtNasaEpochDefinitionTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaEpochDefinitionTests GmatQt)
   add_executable(GmatQtNasaEpochLifecycleTests tests/NasaEpochLifecycleTests.cpp)
   target_link_libraries(GmatQtNasaEpochLifecycleTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaEpochLifecycleTests GmatQt)
   add_executable(GmatQtNasaEpochCloneTests tests/NasaEpochCloneTests.cpp)
   target_link_libraries(GmatQtNasaEpochCloneTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaEpochCloneTests GmatQt)
   add_executable(GmatQtNasaApplyStateTests tests/NasaApplyStateTests.cpp)
   target_link_libraries(GmatQtNasaApplyStateTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaApplyStateTests GmatQt)
   add_executable(GmatQtNasaRevertedDraftTests tests/NasaRevertedDraftTests.cpp)
   target_link_libraries(GmatQtNasaRevertedDraftTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaRevertedDraftTests GmatQt)
   add_executable(GmatQtNasaAttitudeFixedFrameTests tests/NasaAttitudeFixedFrameTests.cpp)
   target_link_libraries(GmatQtNasaAttitudeFixedFrameTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaAttitudeFixedFrameTests GmatQt)
   add_executable(GmatQtNasaAttitudeDefinitionTests tests/NasaAttitudeDefinitionTests.cpp)
   target_link_libraries(GmatQtNasaAttitudeDefinitionTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaAttitudeDefinitionTests GmatQt)
   add_executable(GmatQtNasaVisualTransformTests tests/NasaVisualTransformTests.cpp)
   target_link_libraries(GmatQtNasaVisualTransformTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaVisualTransformTests GmatQt)
   set(pov_visual_driver "${CMAKE_CURRENT_BINARY_DIR}/pov-visual/Render.cpp")
   add_custom_command(OUTPUT "${pov_visual_driver}"
      COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/GeneratePovVisualWitness.py"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaVisualTransformTests.cpp" "${pov_visual_driver}"
      DEPENDS tests/GeneratePovVisualWitness.py tests/NasaVisualTransformTests.cpp
      VERBATIM)
   set_source_files_properties("${pov_visual_driver}" PROPERTIES HEADER_FILE_ONLY TRUE)
   add_executable(GmatQtPovVisualTests tests/PovVisualTests.cpp "${pov_visual_driver}")
   target_include_directories(GmatQtPovVisualTests PRIVATE "${CMAKE_CURRENT_BINARY_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}/tests")
   target_link_libraries(GmatQtPovVisualTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtPovVisualTests GmatQt)
   add_executable(GmatQtNasaReportOutputTests tests/NasaReportOutputTests.cpp)
   target_link_libraries(GmatQtNasaReportOutputTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaReportOutputTests GmatQt)
   add_executable(GmatQtNasaOrbitalParameterTests tests/NasaAssignmentTests.cpp)
   target_link_libraries(GmatQtNasaOrbitalParameterTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaOrbitalParameterTests GmatQt)
   add_executable(GmatQtNasaOptimizeControlTests tests/NasaOptimizeControlTests.cpp)
   target_link_libraries(GmatQtNasaOptimizeControlTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaOptimizeControlTests GmatQt)
   add_executable(GmatQtNasaBallisticSrpTests tests/NasaBallisticSrpTests.cpp)
   target_link_libraries(GmatQtNasaBallisticSrpTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaBallisticSrpTests GmatQt)
   add_executable(GmatQtNasaCannonballDragTests tests/NasaCannonballDragTests.cpp)
   target_link_libraries(GmatQtNasaCannonballDragTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaCannonballDragTests GmatQt)
   add_executable(GmatQtNasaHarmonicGravityTests tests/NasaHarmonicGravityTests.cpp)
   target_link_libraries(GmatQtNasaHarmonicGravityTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaHarmonicGravityTests GmatQt)
   add_executable(GmatQtNasaMarkPointTests tests/NasaMarkPointTests.cpp)
   target_link_libraries(GmatQtNasaMarkPointTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaMarkPointTests GmatQt)
   add_executable(GmatQtNasaOrbitStarControlTests tests/NasaOrbitStarControlTests.cpp)
   target_link_libraries(GmatQtNasaOrbitStarControlTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaOrbitStarControlTests GmatQt)
   add_executable(GmatQtNasaOrbitGuideTests tests/NasaOrbitGuideTests.cpp)
   target_link_libraries(GmatQtNasaOrbitGuideTests PRIVATE GmatQtFrontend Qt6::Test)
   add_executable(GmatQtNasaAssignmentTests tests/NasaAssignmentTests.cpp)
   target_link_libraries(GmatQtNasaAssignmentTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaAssignmentTests GmatQt)
   add_executable(GmatQtNasaCommandMechanismTests tests/NasaCommandMechanismTests.cpp)
   target_link_libraries(GmatQtNasaCommandMechanismTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaCommandMechanismTests GmatQt)
   add_executable(GmatQtNasaPanelMechanismTests tests/NasaPanelMechanismTests.cpp)
   target_link_libraries(GmatQtNasaPanelMechanismTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaPanelMechanismTests GmatQt)
   add_executable(GmatQtNasaImpulsiveFrameTests tests/NasaImpulsiveFrameTests.cpp)
   target_link_libraries(GmatQtNasaImpulsiveFrameTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaImpulsiveFrameTests GmatQt)
   add_executable(GmatQtNasaThrusterIntegrationTests tests/NasaThrusterIntegrationTests.cpp)
   target_link_libraries(GmatQtNasaThrusterIntegrationTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaThrusterIntegrationTests GmatQt)
   add_executable(GmatQtNasaThrusterFrameTests tests/NasaThrusterFrameTests.cpp)
   target_link_libraries(GmatQtNasaThrusterFrameTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaThrusterFrameTests GmatQt)
   add_executable(GmatQtNasaThrusterPolynomialTests tests/NasaThrusterPolynomialTests.cpp)
   target_link_libraries(GmatQtNasaThrusterPolynomialTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaThrusterPolynomialTests GmatQt)
   add_executable(GmatQtNasaTankParameterTests tests/NasaTankParameterTests.cpp)
   target_link_libraries(GmatQtNasaTankParameterTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaTankParameterTests GmatQt)
   add_executable(GmatQtNasaReadonlyGeodeticTests tests/NasaReadonlyGeodeticTests.cpp)
   target_link_libraries(GmatQtNasaReadonlyGeodeticTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaReadonlyGeodeticTests GmatQt)
   add_executable(GmatQtNasaBetaAngleTests tests/NasaBetaAngleTests.cpp)
   target_link_libraries(GmatQtNasaBetaAngleTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaBetaAngleTests GmatQt)
   add_executable(GmatQtNasaStmParameterTests tests/NasaStmParameterTests.cpp)
   target_link_libraries(GmatQtNasaStmParameterTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaStmParameterTests GmatQt)
   add_executable(GmatQtStmSelectedFrameTests tests/StmSelectedFrameTests.cpp)
   target_link_libraries(GmatQtStmSelectedFrameTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtStmSelectedFrameTests GmatQt)
   add_executable(GmatQtNasaFunctionDefinitionTests tests/NasaFunctionDefinitionTests.cpp)
   target_link_libraries(GmatQtNasaFunctionDefinitionTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaFunctionDefinitionTests GmatQt)
   add_executable(GmatFunctionOutputScopeTests tests/FunctionOutputScopeTests.cpp)
   target_link_libraries(GmatFunctionOutputScopeTests PRIVATE GmatUtil)
   add_executable(GmatFunctionAutomaticOutputScopeTests tests/FunctionAutomaticOutputScopeTests.cpp)
   target_link_libraries(GmatFunctionAutomaticOutputScopeTests PRIVATE GmatUtil)
   add_executable(GmatQtNasaReadonlyTests tests/NasaReadonlyTests.cpp)
   target_link_libraries(GmatQtNasaReadonlyTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaReadonlyTests GmatQt)
   add_executable(GmatQtNasaFunctionFrameTests tests/NasaFunctionFrameTests.cpp)
   target_link_libraries(GmatQtNasaFunctionFrameTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaFunctionFrameTests GmatQt)
   add_executable(GmatQtNasaFunctionControlTests tests/NasaFunctionControlTests.cpp)
   target_link_libraries(GmatQtNasaFunctionControlTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaFunctionControlTests GmatQt)
   add_executable(GmatQtNasaFunctionValidationIsolationTests tests/NasaFunctionValidationIsolationTests.cpp)
   target_link_libraries(GmatQtNasaFunctionValidationIsolationTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaFunctionValidationIsolationTests GmatQt)
   add_executable(GmatQtNasaFunctionValidationTests tests/NasaFunctionValidationTests.cpp)
   target_link_libraries(GmatQtNasaFunctionValidationTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionValidationTests GmatQt)
   add_executable(GmatQtNasaFunctionDeclarationTests tests/NasaFunctionDeclarationTests.cpp)
   target_link_libraries(GmatQtNasaFunctionDeclarationTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionDeclarationTests GmatQt)
   add_executable(GmatQtNasaBurnCanonicalParameterTests tests/NasaBurnCanonicalParameterTests.cpp)
   target_link_libraries(GmatQtNasaBurnCanonicalParameterTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaBurnCanonicalParameterTests GmatQt)
   add_executable(GmatQtNasaFunctionPropagatorGlobalTests tests/NasaFunctionPropagatorGlobalTests.cpp)
   target_link_libraries(GmatQtNasaFunctionPropagatorGlobalTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionPropagatorGlobalTests GmatQt)
   add_executable(GmatQtNasaFunctionResourceTests tests/NasaFunctionResourceTests.cpp)
   target_link_libraries(GmatQtNasaFunctionResourceTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionResourceTests GmatQt)
   # Test-only external provider: deliberately not linked into GmatQt and not
   # installed/enabled in the shipped startup. CTest passes the library as input.
   add_library(GmatQtExternalAcceptancePlugin SHARED tests/ExternalAcceptancePlugin.cpp)
   target_link_libraries(GmatQtExternalAcceptancePlugin PRIVATE GmatBase GmatUtil)
   set_target_properties(GmatQtExternalAcceptancePlugin PROPERTIES
      LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/acceptance-plugins"
      RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/acceptance-plugins"
      OUTPUT_NAME GmatQtExternalAcceptance)
   add_executable(GmatQtNasaExternalPluginTests tests/NasaExternalPluginTests.cpp)
   target_link_libraries(GmatQtNasaExternalPluginTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaExternalPluginTests GmatQt GmatQtExternalAcceptancePlugin)
   add_executable(GmatQtNasaFunctionFilePolicyTests tests/NasaFunctionFilePolicyTests.cpp)
   target_link_libraries(GmatQtNasaFunctionFilePolicyTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionFilePolicyTests GmatQt)
   add_executable(GmatQtNasaFunctionBuiltinTests tests/NasaFunctionBuiltinTests.cpp)
   target_link_libraries(GmatQtNasaFunctionBuiltinTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionBuiltinTests GmatQt)
   add_executable(GmatQtNasaResourceCopyTests tests/NasaResourceCopyTests.cpp)
   target_link_libraries(GmatQtNasaResourceCopyTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaResourceCopyTests GmatQt)
   add_executable(GmatQtNasaFunctionReferenceTests tests/NasaFunctionReferenceTests.cpp)
   target_link_libraries(GmatQtNasaFunctionReferenceTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionReferenceTests GmatQt)
   add_executable(GmatQtNasaCreatableResourceCatalogTests tests/NasaCreatableResourceCatalogTests.cpp)
   target_link_libraries(GmatQtNasaCreatableResourceCatalogTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaCreatableResourceCatalogTests GmatQt)
   add_executable(GmatQtNasaFunctionIoTests tests/NasaFunctionIoTests.cpp)
   target_link_libraries(GmatQtNasaFunctionIoTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaFunctionIoTests GmatQt)
   add_executable(GmatQtNasaSolarAxesTests tests/NasaSolarAxesTests.cpp)
   target_link_libraries(GmatQtNasaSolarAxesTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaSolarAxesTests GmatQt)
   add_executable(GmatQtNasaTopoRuntimeTests tests/NasaTopoRuntimeTests.cpp)
   target_link_libraries(GmatQtNasaTopoRuntimeTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaTopoRuntimeTests GmatQt)
   add_executable(GmatQtNasaOriginFrameTests tests/NasaOriginFrameTests.cpp)
   target_link_libraries(GmatQtNasaOriginFrameTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaOriginFrameTests GmatQt)
   add_executable(GmatQtNasaCircularAxesTests tests/NasaCircularAxesTests.cpp)
   target_link_libraries(GmatQtNasaCircularAxesTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaCircularAxesTests GmatQt)
   add_executable(GmatQtNasaObjectPickerTests tests/NasaObjectPickerTests.cpp)
   target_link_libraries(GmatQtNasaObjectPickerTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaObjectPickerTests GmatQt)
   add_executable(GmatQtNasaObjectAxesTests tests/NasaObjectAxesTests.cpp)
   target_link_libraries(GmatQtNasaObjectAxesTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaObjectAxesTests GmatQt)
   add_executable(GmatQtNasaDynamicAxesTests tests/NasaDynamicAxesTests.cpp)
   target_link_libraries(GmatQtNasaDynamicAxesTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaDynamicAxesTests GmatQt)
   add_executable(GmatQtNasaInertialAxesTests tests/NasaInertialAxesTests.cpp)
   target_link_libraries(GmatQtNasaInertialAxesTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaInertialAxesTests GmatQt)
   target_link_libraries(GmatQtNasaBodySpiceRotationTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaBodySpiceRotationTests GmatQt)
   target_link_libraries(GmatQtNasaBodyOrientationTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaBodyOrientationTests GmatQt)
   target_link_libraries(GmatQtNasaBodyKernelTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaBodyKernelTests GmatQt)
   target_link_libraries(GmatQtNasaPropagationModifierTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaPropagationModifierTests GmatQt)
   target_link_libraries(GmatQtNasaSpkGroupsTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaSpkGroupsTests GmatQt)
   target_link_libraries(GmatQtNasaSpkKernelTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaSpkKernelTests GmatQt)
   target_link_libraries(GmatQtNasaSpkDraftTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaSpkDraftTests GmatQt)
   target_link_libraries(GmatQtNasaSpkTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaSpkTests GmatQt)
   target_include_directories(GmatQtUnicodeFileNameTests PRIVATE ../gmatutil/util ../gmatutil/include)
   target_link_libraries(GmatQtUnicodeFileNameTests PRIVATE GmatUtil Qt6::Widgets)
   find_package(Python3 REQUIRED COMPONENTS Interpreter)
   add_gmat_tutorial_probe()
   add_test(NAME QtTutorials.SemanticDriver COMMAND GmatQtTutorialDriverTests)
   set_tests_properties(QtTutorials.SemanticDriver PROPERTIES LABELS qt-tutorial-support TIMEOUT 30 ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
   add_dependencies(GmatQtTutorialProbe GmatQt)
   add_executable(GmatQtTutorialOrbitRoundTripTests tests/TutorialOrbitRoundTripTests.cpp)
   target_link_libraries(GmatQtTutorialOrbitRoundTripTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtTutorialDescribe tests/DescribeTutorial.cpp)
   target_link_libraries(GmatQtTutorialDescribe PRIVATE GmatQtFrontend)
   add_executable(GmatQtTutorialForceOrderTests tests/TutorialForceOrderTests.cpp)
   target_link_libraries(GmatQtTutorialForceOrderTests PRIVATE GmatQtFrontend)
   add_test(NAME QtTutorials.RunnerContract COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/TutorialRunnerTests.py")
   set_tests_properties(QtTutorials.RunnerContract PROPERTIES LABELS qt-tutorial-support TIMEOUT 30)
   if(UNIX AND NOT APPLE)
      add_custom_target(check-qt-tutorials
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunTutorials.py"
            --build-dir "${CMAKE_BINARY_DIR}" --pause-ms 0
         DEPENDS GmatQtTutorialProbe USES_TERMINAL VERBATIM)
      add_custom_target(watch-qt-tutorials
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunTutorials.py"
            --build-dir "${CMAKE_BINARY_DIR}" --visible
         DEPENDS GmatQtTutorialProbe USES_TERMINAL VERBATIM)
   endif()
   add_executable(GmatQtOrbitRendererTests tests/OrbitRendererTests.cpp)
   target_link_libraries(GmatQtOrbitRendererTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtNativeVectorRenderingTests tests/NativeVectorRenderingTests.cpp)
   target_link_libraries(GmatQtNativeVectorRenderingTests PRIVATE GmatQtFrontend)
   if(UNIX AND NOT APPLE)
      find_program(QT_XVFB_RUN xvfb-run)
      if(QT_XVFB_RUN)
         add_test(NAME QtGui.NativeVectors COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1 QT_SCALE_FACTOR=1
            $<TARGET_FILE:GmatQtNativeVectorRenderingTests>)
         set_tests_properties(QtGui.NativeVectors PROPERTIES LABELS qt-gui TIMEOUT 60)
         add_test(NAME QtGui.NativeOrbit COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtOrbitRendererTests>)
         set_tests_properties(QtGui.NativeOrbit PROPERTIES LABELS qt-gui TIMEOUT 60)
         add_test(NAME QtGui.NativeOrbitHiDPI COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1 QT_SCALE_FACTOR=2
            $<TARGET_FILE:GmatQtOrbitRendererTests>)
         set_tests_properties(QtGui.NativeOrbitHiDPI PROPERTIES LABELS qt-gui TIMEOUT 60)
         add_test(NAME QtGui.NativeOrbitFractionalDPI COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1 QT_SCALE_FACTOR=1.5
            $<TARGET_FILE:GmatQtOrbitRendererTests>)
         set_tests_properties(QtGui.NativeOrbitFractionalDPI PROPERTIES LABELS qt-gui TIMEOUT 60)
      endif()
   endif()
   add_executable(GmatQtTreeActivationTests tests/TreeActivationTests.cpp)
   target_link_libraries(GmatQtTreeActivationTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtTreeActivationTests GmatQt)
   add_executable(GmatQtNasaMissionTreeMenuTests tests/NasaMissionTreeMenuTests.cpp)
   target_link_libraries(GmatQtNasaMissionTreeMenuTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaMissionTreeMenuTests GmatQt)
   add_executable(GmatQtNasaMatlabPathTests tests/NasaMatlabPathTests.cpp)
   target_link_libraries(GmatQtNasaMatlabPathTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaMatlabPathTests GmatQt)
   add_executable(GmatQtNasaFunctionPathTests tests/NasaFunctionPathTests.cpp)
   target_link_libraries(GmatQtNasaFunctionPathTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaFunctionPathTests GmatQt)
   add_executable(GmatQtNasaOptimizerRuleTests tests/NasaOptimizerRuleTests.cpp)
   target_link_libraries(GmatQtNasaOptimizerRuleTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaOptimizerRuleTests GmatQt)
   add_executable(GmatQtNasaMinimizeParameterTests tests/NasaMinimizeParameterTests.cpp)
   target_link_libraries(GmatQtNasaMinimizeParameterTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaMinimizeParameterTests GmatQt)
   add_executable(GmatQtNasaAchieveParameterTests tests/NasaAchieveParameterTests.cpp)
   target_link_libraries(GmatQtNasaAchieveParameterTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaAchieveParameterTests GmatQt)
   add_executable(GmatQtNasaVaryParameterTests tests/NasaVaryParameterTests.cpp)
   target_link_libraries(GmatQtNasaVaryParameterTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaVaryParameterTests GmatQt)
   add_executable(GmatQtVaryNumericPickerTests tests/VaryNumericPickerTests.cpp)
   target_link_libraries(GmatQtVaryNumericPickerTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtVaryNumericPickerTests GmatQt)
   add_executable(GmatQtExactEphemerisPolicyTests tests/ExactEphemerisPolicyGuiTests.cpp)
   target_include_directories(GmatQtExactEphemerisPolicyTests PRIVATE "${CSPICE_DIR}/include")
   target_link_libraries(GmatQtExactEphemerisPolicyTests PRIVATE GmatQtFrontend optimized ${CSPICE_LIB} debug ${CSPICE_LIB_DEBUG})
   add_dependencies(GmatQtExactEphemerisPolicyTests GmatQt)
   add_executable(GmatQtNasaFiniteEndContextTests tests/NasaFiniteEndContextTests.cpp)
   target_link_libraries(GmatQtNasaFiniteEndContextTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFiniteEndContextTests GmatQt)
   add_executable(GmatQtNasaFiniteDefaultWorkflowTests tests/NasaFiniteDefaultWorkflowTests.cpp)
   target_link_libraries(GmatQtNasaFiniteDefaultWorkflowTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFiniteDefaultWorkflowTests GmatQt)
   add_executable(GmatQtNasaFiniteCommandDefaultTests tests/NasaFiniteCommandDefaultTests.cpp)
   target_link_libraries(GmatQtNasaFiniteCommandDefaultTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFiniteCommandDefaultTests GmatQt)
   add_executable(GmatQtNasaFiniteCommandFieldTests tests/NasaFiniteCommandFieldTests.cpp)
   target_link_libraries(GmatQtNasaFiniteCommandFieldTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFiniteCommandFieldTests GmatQt)
   add_executable(GmatQtNasaPlotPickerDragTests tests/NasaPlotPickerDragTests.cpp)
   target_link_libraries(GmatQtNasaPlotPickerDragTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaPlotPickerDragTests GmatQt)
   add_executable(GmatQtNasaPenNoResourcesTests tests/NasaPenNoResourcesTests.cpp)
   target_link_libraries(GmatQtNasaPenNoResourcesTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaPenNoResourcesTests GmatQt)
   add_executable(GmatQtNasaPenFieldControlTests tests/NasaPenFieldControlTests.cpp)
   target_link_libraries(GmatQtNasaPenFieldControlTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaPenFieldControlTests GmatQt)
   add_executable(GmatQtNasaPlotFieldControlTests tests/NasaPlotFieldControlTests.cpp)
   target_link_libraries(GmatQtNasaPlotFieldControlTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaPlotFieldControlTests GmatQt)
   add_executable(GmatQtNasaTypedNameRecoveryTests tests/NasaTypedNameRecoveryTests.cpp)
   target_link_libraries(GmatQtNasaTypedNameRecoveryTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaTypedNameRecoveryTests GmatQt)
   add_executable(GmatQtNasaTypedResourceNameTests tests/NasaTypedResourceNameTests.cpp)
   target_link_libraries(GmatQtNasaTypedResourceNameTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaTypedResourceNameTests GmatQt)
   add_executable(GmatQtNasaSolverParentTests tests/NasaSolverParentTests.cpp)
   target_link_libraries(GmatQtNasaSolverParentTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaSolverParentTests GmatQt)
   add_executable(GmatQtNasaBodyParentCreationTests tests/NasaBodyParentCreationTests.cpp)
   target_link_libraries(GmatQtNasaBodyParentCreationTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaBodyParentCreationTests GmatQt)
   add_executable(GmatQtNasaToggleCheckboxTests tests/NasaToggleCheckboxTests.cpp)
   target_link_libraries(GmatQtNasaToggleCheckboxTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaToggleCheckboxTests GmatQt)
   add_executable(GmatQtNasaVisualSliderCatalogueTests tests/NasaVisualSliderCatalogueTests.cpp)
   target_link_libraries(GmatQtNasaVisualSliderCatalogueTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaVisualSliderCatalogueTests GmatQt)
   add_executable(GmatQtNasaManeuverSelectionTests tests/NasaManeuverSelectionTests.cpp)
   target_link_libraries(GmatQtNasaManeuverSelectionTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaManeuverSelectionTests GmatQt)
   add_executable(GmatQtNasaIfElseFullGridTests tests/NasaIfElseFullGridTests.cpp)
   target_link_libraries(GmatQtNasaIfElseFullGridTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaIfElseFullGridTests GmatQt)
   add_executable(GmatQtNasaControlLogicTests tests/NasaControlLogicTests.cpp)
   target_link_libraries(GmatQtNasaControlLogicTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaControlLogicTests GmatQt)
   add_executable(GmatQtNasaControlBoundaryTests tests/NasaControlBoundaryTests.cpp)
   target_link_libraries(GmatQtNasaControlBoundaryTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaControlBoundaryTests GmatQt)
   add_executable(GmatQtNasaPropagationStopTests tests/NasaPropagationStopTests.cpp)
   target_link_libraries(GmatQtNasaPropagationStopTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaPropagationStopTests GmatQt)
   add_executable(GmatQtNasaSaveResourceTests tests/NasaSaveResourceTests.cpp)
   target_link_libraries(GmatQtNasaSaveResourceTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaSaveResourceTests GmatQt)
   add_executable(GmatQtNasaSaveForceConsumerTests tests/NasaSaveForceConsumerTests.cpp)
   target_link_libraries(GmatQtNasaSaveForceConsumerTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaSaveForceConsumerTests GmatQt)
   add_executable(GmatQtNasaSaveReadonlyInitializationTests tests/NasaSaveReadonlyInitializationTests.cpp)
   target_link_libraries(GmatQtNasaSaveReadonlyInitializationTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaSaveReadonlyInitializationTests GmatQt)
   add_executable(GmatSaveSubscriberNativeTests tests/SaveSubscriberNativeTests.cpp)
   target_link_libraries(GmatSaveSubscriberNativeTests PRIVATE GmatBase GmatUtil)
   # Supplementary fixtures select LegacyData explicitly. Protected original
   # drivers, case files, assertions and default-style outcomes stay intact.
   add_executable(GmatQtSaveLegacyResourceTests tests/SaveLegacyResourceTests.cpp)
   add_executable(GmatQtSaveLegacyReadonlyTests tests/SaveLegacyReadonlyTests.cpp)
   add_executable(GmatQtSaveAttachedPowerConsumerTests tests/SaveAttachedPowerConsumerTests.cpp)
   target_link_libraries(GmatQtSaveAttachedPowerConsumerTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtSaveAttachedPowerConsumerTests GmatQt)
   add_executable(GmatQtSaveLegacyAttachmentTests tests/SaveLegacyAttachmentTests.cpp)
   add_executable(GmatQtSaveLegacyForceConsumerTests tests/SaveLegacyForceConsumerTests.cpp)
   add_executable(GmatQtSaveLegacyNamedForceTests tests/SaveNamedForceConfigurationTests.cpp)
   add_executable(GmatSaveNamedResourceEligibilityTests tests/SaveNamedResourceEligibilityTests.cpp)
   target_link_libraries(GmatSaveNamedResourceEligibilityTests PRIVATE GmatBase GmatUtil Qt6::Core)
   foreach(save_legacy_kind Resource Readonly Attachment ForceConsumer NamedForce)
      if(save_legacy_kind STREQUAL "Readonly")
         set(save_legacy_original NasaSaveReadonlyInitializationTests.cpp)
      elseif(save_legacy_kind STREQUAL "NamedForce")
         set(save_legacy_original NasaSaveResourceTests.cpp)
      else()
         set(save_legacy_original "NasaSave${save_legacy_kind}Tests.cpp")
      endif()
      set(save_legacy_source "${CMAKE_CURRENT_BINARY_DIR}/save-legacy-policy/${save_legacy_kind}.cpp")
      set(save_legacy_receipt "${CMAKE_CURRENT_BINARY_DIR}/save-legacy-policy/${save_legacy_kind}.json")
      add_custom_command(OUTPUT "${save_legacy_source}" "${save_legacy_receipt}"
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/GenerateSaveLegacyPolicyWitness.py"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/${save_legacy_original}"
            "${save_legacy_source}" "${save_legacy_receipt}" "${save_legacy_kind}"
         DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/${save_legacy_original}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/GenerateSaveLegacyPolicyWitness.py"
         VERBATIM)
      # The small source wrapper exposes the QApplication test entry point to
      # acceptance discovery; its included driver is generated before compile.
      set_source_files_properties("${save_legacy_source}" PROPERTIES HEADER_FILE_ONLY TRUE)
      target_sources(GmatQtSaveLegacy${save_legacy_kind}Tests PRIVATE "${save_legacy_source}")
      target_include_directories(GmatQtSaveLegacy${save_legacy_kind}Tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/tests" "${CMAKE_CURRENT_BINARY_DIR}")
      target_link_libraries(GmatQtSaveLegacy${save_legacy_kind}Tests PRIVATE GmatQtFrontend)
      add_dependencies(GmatQtSaveLegacy${save_legacy_kind}Tests GmatQt)
   endforeach()

   add_executable(GmatQtNasaSaveAttachmentTests tests/NasaSaveAttachmentTests.cpp)
   target_link_libraries(GmatQtNasaSaveAttachmentTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaSaveAttachmentTests GmatQt)
   add_executable(GmatQtNasaScriptEventTests tests/NasaScriptEventTests.cpp)
   target_link_libraries(GmatQtNasaScriptEventTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaScriptEventTests GmatQt)
   add_executable(GmatQtNasaScriptEventCommandTests tests/NasaScriptEventCommandTests.cpp)
   target_link_libraries(GmatQtNasaScriptEventCommandTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaScriptEventCommandTests GmatQt)
   add_executable(GmatQtYukonQPTests tests/YukonQPTests.cpp
      ../../plugins/YukonOptimizerPlugin/src/base/solver/MinQP.cpp
      ../../plugins/YukonOptimizerPlugin/src/base/solver/NLPFunctionGenerator.cpp
      ../../plugins/YukonOptimizerPlugin/src/base/solver/YukonUserProblem.cpp)
   target_include_directories(GmatQtYukonQPTests PRIVATE
      ../../plugins/YukonOptimizerPlugin/src/base/solver
      ../../plugins/YukonOptimizerPlugin/src/base/include)
   target_link_libraries(GmatQtYukonQPTests PRIVATE GmatQtFrontend)
   target_compile_definitions(GmatQtYukonQPTests PRIVATE $<$<PLATFORM_ID:Windows>:YUKON_EXPORTS>)
   add_executable(GmatQtYukonElasticToleranceTests tests/YukonElasticToleranceTests.cpp)
   target_include_directories(GmatQtYukonElasticToleranceTests PRIVATE
      ../../plugins/YukonOptimizerPlugin/src/base/solver
      ../../plugins/YukonOptimizerPlugin/src/base/include)
   target_link_libraries(GmatQtYukonElasticToleranceTests PRIVATE GmatQtFrontend YukonOptimizer)
   if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
      add_executable(GmatQtForGuardTests tests/ForGuardTests.cpp ../base/command/For.cpp)
      target_link_libraries(GmatQtForGuardTests PRIVATE GmatQtFrontend)
      add_executable(GmatQtForRuntimeGuardTests tests/ForGuardTests.cpp)
      target_link_libraries(GmatQtForRuntimeGuardTests PRIVATE GmatQtFrontend)
      if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
         target_compile_options(GmatQtForGuardTests PRIVATE -O0 -frounding-math -ftrapping-math)
      endif()
   endif()
   add_executable(GmatQtNasaBodyTextureTests tests/NasaBodyTextureTests.cpp)
   target_link_libraries(GmatQtNasaBodyTextureTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaBodyTextureTests GmatQt)
   add_executable(GmatQtNasaVf13adResourceTests tests/NasaVf13adResourceTests.cpp)
   target_link_libraries(GmatQtNasaVf13adResourceTests PRIVATE GmatQtFrontend Qt6::Test)
   add_executable(GmatQtSolverReportStateTests tests/SolverReportStateTests.cpp)
   target_link_libraries(GmatQtSolverReportStateTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtSolverReportStateTests GmatQt)
   add_executable(GmatQtNasaVf13adProgressTests tests/NasaVf13adProgressTests.cpp)
   target_link_libraries(GmatQtNasaVf13adProgressTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaVf13adProgressTests GmatQt)
   add_executable(GmatQtNasaInputCatalogTests tests/NasaInputCatalogTests.cpp)
   target_link_libraries(GmatQtNasaInputCatalogTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtConfiguredInputCatalog tests/ConfiguredInputCatalog.cpp)
   target_link_libraries(GmatQtConfiguredInputCatalog PRIVATE GmatQtFrontend)
   add_executable(GmatQtNasaGroundIntegrationSkipTests tests/NasaGroundTrackIntegrationSkipTests.cpp)
   add_executable(GmatQtNasaVaryWarningTests tests/NasaVaryWarningTests.cpp)
   target_link_libraries(GmatQtNasaVaryWarningTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaVaryWarningTests GmatQt YukonOptimizer)
   add_executable(GmatQtPlotIntegrationStepTests tests/PlotIntegrationStepTests.cpp)
   target_link_libraries(GmatQtPlotIntegrationStepTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtPlotIntegrationStepTests GmatQt)
   add_executable(GmatQtStepPublicationTests tests/StepPublicationTests.cpp)
   target_link_libraries(GmatQtStepPublicationTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtStepPublicationTests GmatQt ExtraPropagators)
   add_executable(GmatQtAcceptedStepTransactionTests tests/AcceptedStepTransactionTests.cpp)
   target_link_libraries(GmatQtAcceptedStepTransactionTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtAcceptedStepTransactionTests GmatQt ExtraPropagators)
   add_executable(GmatQtAcceptedStepGranularityTests tests/AcceptedStepGranularityTests.cpp)
   add_executable(GmatQtStationCrossingKernelTests tests/StationCrossingKernelTests.cpp)
   target_link_libraries(GmatQtStationCrossingKernelTests PRIVATE GmatQtFrontend)
   target_include_directories(GmatQtStationCrossingKernelTests PRIVATE "${CSPICE_DIR}/include")
   add_dependencies(GmatQtStationCrossingKernelTests GmatQt)
   add_executable(GmatQtStationEventParameterTests tests/StationEventParameterTests.cpp)
   target_link_libraries(GmatQtStationEventParameterTests PRIVATE GmatQtFrontend)
   target_include_directories(GmatQtStationEventParameterTests PRIVATE "${CSPICE_DIR}/include")
   add_dependencies(GmatQtStationEventParameterTests GmatQt EventLocator)
   target_link_libraries(GmatQtAcceptedStepGranularityTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtAcceptedStepGranularityTests GmatQt)
   target_link_libraries(GmatQtNasaGroundIntegrationSkipTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaGroundIntegrationSkipTests GmatQt)
   add_executable(GmatQtNasaPlotCadenceTests tests/NasaPlotCadenceTests.cpp)
   target_link_libraries(GmatQtNasaPlotCadenceTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaPlotCadenceTests GmatQt)
   add_executable(GmatQtNasaTrajectoryColorTests tests/NasaTrajectoryColorTests.cpp)
   target_link_libraries(GmatQtNasaTrajectoryColorTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaTrajectoryColorTests GmatQt)
   add_executable(GmatQtNasaPlotAxisSelectionTests tests/NasaPlotAxisSelectionTests.cpp)
   target_link_libraries(GmatQtNasaPlotAxisSelectionTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaPlotAxisSelectionTests GmatQt)
   add_executable(GmatQtNasaUnitInputTests tests/NasaUnitInputTests.cpp)
   target_link_libraries(GmatQtNasaUnitInputTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaUnitInputTests GmatQt)
   add_executable(GmatQtAccelerationContextTests tests/AccelerationContextTests.cpp)
   target_link_libraries(GmatQtAccelerationContextTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtAccelerationContextTests GmatQt)
   add_executable(GmatQtOrientationOnlyTests tests/OrientationOnlyTests.cpp)
   target_link_libraries(GmatQtOrientationOnlyTests PRIVATE GmatBase GmatUtil Qt6::Widgets)
   add_executable(GmatQtAccelerationHandoffTests tests/AccelerationHandoffTests.cpp)
   target_link_libraries(GmatQtAccelerationHandoffTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtAccelerationHandoffTests GmatQt)
   add_dependencies(GmatQtNasaVf13adResourceTests GmatQt)
   add_executable(GmatQtNasaIntegratorControlsTests tests/NasaIntegratorControlsTests.cpp)
   target_link_libraries(GmatQtNasaIntegratorControlsTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaIntegratorControlsTests GmatQt)
   add_executable(GmatQtNasaFiniteBurnSelectionTests tests/NasaFiniteBurnSelectionTests.cpp)
   target_link_libraries(GmatQtNasaFiniteBurnSelectionTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFiniteBurnSelectionTests GmatQt)
   add_executable(GmatQtNasaResourceScriptTests tests/NasaResourceScriptTests.cpp)
   target_link_libraries(GmatQtNasaResourceScriptTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaResourceScriptTests GmatQt)
   add_executable(GmatQtNasaBodyScriptTests tests/NasaBodyScriptTests.cpp)
   target_link_libraries(GmatQtNasaBodyScriptTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaBodyScriptTests GmatQt)
   add_executable(GmatQtNasaBodyCloseTests tests/NasaBodyCloseTests.cpp)
   target_link_libraries(GmatQtNasaBodyCloseTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaBodyCloseTests GmatQt)
   add_executable(GmatQtNasaBodyMechanismTests tests/NasaBodyMechanismTests.cpp)
   target_link_libraries(GmatQtNasaBodyMechanismTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaBodyMechanismTests GmatQt)
   add_executable(GmatQtNasaBodyAppearanceTests tests/NasaBodyAppearanceTests.cpp)
   target_link_libraries(GmatQtNasaBodyAppearanceTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaBodyAppearanceTests GmatQt)
   add_executable(GmatQtNasaBodyControlTests tests/NasaBodyControlTests.cpp)
   target_link_libraries(GmatQtNasaBodyControlTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaBodyControlTests GmatQt)
   add_executable(GmatQtNasaReportLoopTests tests/NasaReportLoopTests.cpp)
   target_link_libraries(GmatQtNasaReportLoopTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaReportLoopTests GmatQt)
   add_executable(GmatQtNasaYukonParallelTests tests/NasaYukonParallelTests.cpp)
   target_include_directories(GmatQtNasaYukonParallelTests PRIVATE
      ../../plugins/YukonOptimizerPlugin/src/base/solver
      ../../plugins/YukonOptimizerPlugin/src/base/include)
   target_link_libraries(GmatQtNasaYukonParallelTests PRIVATE GmatQtFrontend YukonOptimizer)
   add_executable(GmatQtNasaCloneReferenceInventory tests/NasaCloneReferenceInventory.cpp)
   target_link_libraries(GmatQtNasaCloneReferenceInventory PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaCloneReferenceInventory GmatQt)
   add_executable(GmatQtNasaBaryMembershipTests tests/NasaBaryMembershipTests.cpp)
   target_link_libraries(GmatQtNasaBaryMembershipTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaBaryMembershipTests GmatQt)
   add_executable(GmatQtNasaCloneAllTests tests/NasaCloneAllTests.cpp)
   target_link_libraries(GmatQtNasaCloneAllTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaCloneAllTests GmatQt)
   add_executable(GmatQtNasaCloneAllInventory tests/NasaCloneAllInventory.cpp)
   target_link_libraries(GmatQtNasaCloneAllInventory PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaCloneAllInventory GmatQt)
   add_executable(GmatQtNasaSubscriberGlobalLoopTests tests/NasaSubscriberGlobalLoopTests.cpp)
   target_link_libraries(GmatQtNasaSubscriberGlobalLoopTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaSubscriberGlobalLoopTests GmatQt)
   add_executable(GmatQtNasaBurnObjectLoopTests tests/NasaBurnObjectLoopTests.cpp)
   target_link_libraries(GmatQtNasaBurnObjectLoopTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaBurnObjectLoopTests GmatQt)
   add_executable(GmatQtNasaConditionalObjectLoopTests tests/NasaConditionalObjectLoopTests.cpp)
   target_link_libraries(GmatQtNasaConditionalObjectLoopTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaConditionalObjectLoopTests GmatQt)
   add_executable(GmatQtNasaSolverManyTests tests/NasaSolverManyTests.cpp)
   target_link_libraries(GmatQtNasaSolverManyTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaSolverManyTests GmatQt)
   add_executable(GmatQtNasaSolverLeafTests tests/NasaSolverLeafTests.cpp)
   target_link_libraries(GmatQtNasaSolverLeafTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaSolverLeafTests GmatQt)
   add_executable(GmatQtNasaSolverNestingRejectionTests tests/NasaSolverNestingRejectionTests.cpp)
   target_link_libraries(GmatQtNasaSolverNestingRejectionTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaSolverNestingRejectionTests GmatQt)
   add_executable(GmatQtNasaSolverMenuCatalogueTests tests/NasaSolverMenuCatalogueTests.cpp)
   target_link_libraries(GmatQtNasaSolverMenuCatalogueTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaSolverMenuCatalogueTests GmatQt)
   add_executable(GmatQtNasaSolverContextTests tests/NasaSolverContextTests.cpp)
   target_link_libraries(GmatQtNasaSolverContextTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaSolverContextTests GmatQt)
   add_executable(GmatQtNasaSolverTreeTests tests/NasaSolverTreeTests.cpp)
   target_link_libraries(GmatQtNasaSolverTreeTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaSolverTreeTests GmatQt)
   add_executable(GmatQtNasaCommandTreeTests tests/NasaCommandTreeTests.cpp)
   target_link_libraries(GmatQtNasaCommandTreeTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaCommandTreeTests GmatQt)
   foreach(save_tree_policy Worksheet LegacyData)
      set(save_tree_source "${CMAKE_CURRENT_BINARY_DIR}/save-tree-policy/${save_tree_policy}.cpp")
      set(save_tree_receipt "${CMAKE_CURRENT_BINARY_DIR}/save-tree-policy/${save_tree_policy}.json")
      add_custom_command(OUTPUT "${save_tree_source}" "${save_tree_receipt}"
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/GenerateSaveTreePolicyWitness.py"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandTreeTests.cpp" "${save_tree_source}" "${save_tree_receipt}" ${save_tree_policy}
         DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandTreeTests.cpp"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/GenerateSaveTreePolicyWitness.py" VERBATIM)
      set_source_files_properties("${save_tree_source}" PROPERTIES HEADER_FILE_ONLY TRUE)
      add_executable(GmatQtSaveTree${save_tree_policy}Tests "tests/SaveTree${save_tree_policy}Tests.cpp" "${save_tree_source}")
      target_link_libraries(GmatQtSaveTree${save_tree_policy}Tests PRIVATE GmatQtFrontend Qt6::Test)
      target_include_directories(GmatQtSaveTree${save_tree_policy}Tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/tests" "${CMAKE_CURRENT_BINARY_DIR}")
      add_dependencies(GmatQtSaveTree${save_tree_policy}Tests GmatQt)
   endforeach()
   add_executable(GmatQtNasaObjectSelectionTests tests/NasaObjectSelectionTests.cpp)
   target_link_libraries(GmatQtNasaObjectSelectionTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaObjectSelectionTests GmatQt)
   add_executable(GmatQtNasaBuiltinSsbTests tests/NasaBuiltinSsbTests.cpp)
   target_link_libraries(GmatQtNasaBuiltinSsbTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaBuiltinSsbTests GmatQt GmatQtNasaSsbOracle)
   add_executable(GmatQtNasaSsbOracle tests/NasaSsbOracle.cpp)
   target_link_libraries(GmatQtNasaSsbOracle PRIVATE GmatQtFrontend Qt6::Core)
   add_executable(GmatQtNasaFrameDeleteTests tests/NasaFrameDeleteTests.cpp)
   target_link_libraries(GmatQtNasaFrameDeleteTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFrameDeleteTests GmatQt)
   add_executable(GmatQtNasaBodyOpenTests tests/NasaBodyOpenTests.cpp)
   target_link_libraries(GmatQtNasaBodyOpenTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaBodyOpenTests GmatQt)
   add_executable(GmatQtNasaClosedLoadTests tests/NasaClosedLoadTests.cpp)
   target_link_libraries(GmatQtNasaClosedLoadTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaClosedLoadTests GmatQt)
   add_executable(GmatQtNasaNumericalCapacityTests tests/NasaNumericalCapacityTests.cpp)
   target_link_libraries(GmatQtNasaNumericalCapacityTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaNumericalCapacityTests GmatQt)
   add_executable(GmatQtNasaFk5DynamicsTests tests/NasaFk5DynamicsTests.cpp)
   target_link_libraries(GmatQtNasaFk5DynamicsTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFk5DynamicsTests GmatQt)
   add_executable(GmatQtNasaForceControlInventoryTests tests/NasaForceControlInventoryTests.cpp)
   target_link_libraries(GmatQtNasaForceControlInventoryTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaForceControlInventoryTests GmatQt)
   add_executable(GmatQtNasaSpkWriterBoundaryTests tests/NasaSpkWriterBoundaryTests.cpp)
   target_link_libraries(GmatQtNasaSpkWriterBoundaryTests PRIVATE GmatBase GmatUtil Qt6::Widgets)
   add_executable(GmatQtNasaPublicationEpochTests tests/NasaPublicationEpochTests.cpp)
   target_link_libraries(GmatQtNasaPublicationEpochTests PRIVATE GmatBase GmatUtil Qt6::Widgets)
   add_executable(GmatQtNasaSpkCanonicalEpochTests tests/NasaSpkCanonicalEpochTests.cpp)
   target_link_libraries(GmatQtNasaSpkCanonicalEpochTests PRIVATE GmatBase GmatUtil Qt6::Widgets)
   add_executable(GmatQtNasaObjectAccelerationDerivativeTests tests/NasaObjectAccelerationDerivativeTests.cpp)
   target_link_libraries(GmatQtNasaObjectAccelerationDerivativeTests PRIVATE GmatBase GmatUtil Qt6::Widgets)
   add_executable(GmatQtIcrfLoaderLifecycleTests tests/IcrfLoaderLifecycleTests.cpp)
   target_link_libraries(GmatQtIcrfLoaderLifecycleTests PRIVATE GmatBase GmatUtil Qt6::Widgets)
   add_dependencies(GmatQtIcrfLoaderLifecycleTests GmatQt)
   add_executable(GmatQtGroundTrackGeodeticTests tests/GroundTrackGeodeticTests.cpp)
   target_link_libraries(GmatQtGroundTrackGeodeticTests PRIVATE GmatBase GmatUtil Qt6::Widgets)
   add_dependencies(GmatQtGroundTrackGeodeticTests GmatQt)
   add_executable(GmatQtDeFileDomainTests tests/DeFileDomainTests.cpp)
   target_link_libraries(GmatQtDeFileDomainTests PRIVATE GmatBase GmatUtil Qt6::Widgets)
   add_dependencies(GmatQtDeFileDomainTests GmatQt)
   add_executable(GmatQtDeFileDeltaBoundaryTests tests/DeFileDeltaBoundaryTests.cpp)
   target_link_libraries(GmatQtDeFileDeltaBoundaryTests PRIVATE GmatBase GmatUtil Qt6::Widgets)
   add_dependencies(GmatQtDeFileDeltaBoundaryTests GmatQt)
   add_executable(GmatQtNasaOriginRelativeStateTests tests/NasaOriginRelativeStateTests.cpp)
   target_link_libraries(GmatQtNasaOriginRelativeStateTests PRIVATE GmatBase GmatUtil Qt6::Widgets)
   add_executable(GmatQtNasaSharedSampleTests tests/NasaSharedSampleTests.cpp)
   target_link_libraries(GmatQtNasaSharedSampleTests PRIVATE GmatBase GmatUtil Qt6::Widgets)
   add_executable(GmatQtNasaSrpModelChoiceTests tests/NasaSrpModelChoiceTests.cpp)
   target_link_libraries(GmatQtNasaSrpModelChoiceTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaSrpModelChoiceTests GmatQt)
   add_executable(GmatQtNasaDragModelChoiceTests tests/NasaDragModelChoiceTests.cpp)
   target_link_libraries(GmatQtNasaDragModelChoiceTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaDragModelChoiceTests GmatQt)
   add_executable(GmatQtNasaHardwareUnitTests tests/NasaHardwareUnitTests.cpp)
   target_link_libraries(GmatQtNasaHardwareUnitTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaHardwareUnitTests GmatQt)
   add_executable(GmatQtNasaForceRouteTests tests/NasaForceRouteTests.cpp)
   target_link_libraries(GmatQtNasaForceRouteTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaForceRouteTests GmatQt)
   if(PLUGIN_MSISE86ATMOSPHERE)
      add_executable(GmatQtNasaMsise86Tests tests/NasaMsise86Tests.cpp)
      target_link_libraries(GmatQtNasaMsise86Tests PRIVATE GmatQtFrontend Qt6::Test)
      add_dependencies(GmatQtNasaMsise86Tests GmatQt Msise86)
      add_executable(GmatQtNasaMsise86BoundaryTests tests/NasaMsise86BoundaryTests.cpp)
      target_link_libraries(GmatQtNasaMsise86BoundaryTests PRIVATE GmatQtFrontend)
      add_dependencies(GmatQtNasaMsise86BoundaryTests GmatQt Msise86)
   endif()
   add_executable(GmatQtNasaWeatherChoiceTests tests/NasaWeatherChoiceTests.cpp)
   target_link_libraries(GmatQtNasaWeatherChoiceTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaWeatherChoiceTests GmatQt)
   add_executable(GmatQtNasaForceInputBoundaryTests tests/NasaForceInputBoundaryTests.cpp)
   target_link_libraries(GmatQtNasaForceInputBoundaryTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaForceInputBoundaryTests GmatQt)
   add_executable(GmatQtNasaUserBodyAllCloneTests tests/NasaUserBodyAllCloneTests.cpp)
   target_link_libraries(GmatQtNasaUserBodyAllCloneTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaUserBodyAllCloneTests GmatQt)
   add_executable(GmatQtNasaUserBodyCloneRenameTests tests/NasaUserBodyCloneRenameTests.cpp)
   target_link_libraries(GmatQtNasaUserBodyCloneRenameTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaUserBodyCloneRenameTests GmatQt)
   add_executable(GmatQtNasaUserBodyDeleteTests tests/NasaUserBodyDeleteTests.cpp)
   target_link_libraries(GmatQtNasaUserBodyDeleteTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaUserBodyDeleteTests GmatQt)
   add_executable(GmatQtNasaUserBodyRenameTests tests/NasaUserBodyRenameTests.cpp)
   target_link_libraries(GmatQtNasaUserBodyRenameTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaUserBodyRenameTests GmatQt)
   add_executable(GmatQtNasaUserBodyDefaultCloneTests tests/NasaUserBodyDefaultCloneTests.cpp)
   target_link_libraries(GmatQtNasaUserBodyDefaultCloneTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaUserBodyDefaultCloneTests GmatQt)
   add_executable(GmatQtNasaUserBodyCloneTests tests/NasaUserBodyCloneTests.cpp)
   target_link_libraries(GmatQtNasaUserBodyCloneTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaUserBodyCloneTests GmatQt)
   add_executable(GmatQtNasaClonePolicyTests tests/NasaClonePolicyTests.cpp)
   target_link_libraries(GmatQtNasaClonePolicyTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaClonePolicyTests GmatQt)
   add_executable(GmatQtNasaCommandReferenceTests tests/NasaCommandReferenceTests.cpp)
   target_link_libraries(GmatQtNasaCommandReferenceTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaCommandReferenceTests GmatQt)
   add_executable(GmatQtNasaPanelLifecycleTests tests/NasaPanelLifecycleTests.cpp)
   target_link_libraries(GmatQtNasaPanelLifecycleTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaPanelLifecycleTests GmatQt)
   add_executable(GmatQtNasaControlLeafOrderTests tests/NasaControlLeafOrderTests.cpp)
   target_link_libraries(GmatQtNasaControlLeafOrderTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaControlLeafOrderTests GmatQt)
   add_executable(GmatQtNasaControlTreeTests tests/NasaControlTreeTests.cpp)
   target_link_libraries(GmatQtNasaControlTreeTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaControlTreeTests GmatQt)
   add_executable(GmatQtNasaTypedCommitTests tests/NasaTypedCommitTests.cpp)
   target_link_libraries(GmatQtNasaTypedCommitTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaTypedCommitTests GmatQt)
   add_executable(GmatQtNasaFormationScriptTests tests/NasaFormationScriptTests.cpp)
   target_link_libraries(GmatQtNasaFormationScriptTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFormationScriptTests GmatQt)
   add_executable(GmatQtNasaFormationTests tests/NasaFormationTests.cpp)
   target_link_libraries(GmatQtNasaFormationTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFormationTests GmatQt)
   add_executable(GmatQtNasaVaryOptimizePropertyTests tests/NasaVaryOptimizePropertyTests.cpp)
   target_link_libraries(GmatQtNasaVaryOptimizePropertyTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaVaryOptimizePropertyTests GmatQt)
   add_executable(GmatQtNasaVf13adVaryTests tests/NasaVf13adVaryTests.cpp)
   target_link_libraries(GmatQtNasaVf13adVaryTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaVf13adVaryTests GmatQt)
   add_executable(GmatQtNasaVf13adCreationTests tests/NasaVf13adCreationTests.cpp)
   target_link_libraries(GmatQtNasaVf13adCreationTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaVf13adCreationTests GmatQt)
   add_executable(GmatQtNasaResourceNameTests tests/NasaResourceNameTests.cpp)
   target_link_libraries(GmatQtNasaResourceNameTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaResourceNameTests GmatQt)
   add_executable(GmatQtNasaHelpContactTests tests/NasaHelpContactTests.cpp)
   set_target_properties(GmatQtNasaHelpContactTests PROPERTIES AUTOMOC ON)
   target_link_libraries(GmatQtNasaHelpContactTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaHelpContactTests GmatQt)
   add_executable(GmatQtNasaHelpLinkTests tests/NasaHelpLinkTests.cpp)
   set_target_properties(GmatQtNasaHelpLinkTests PROPERTIES AUTOMOC ON)
   target_link_libraries(GmatQtNasaHelpLinkTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaHelpLinkTests GmatQt)
   add_executable(GmatQtNasaScriptPreviewTests tests/NasaScriptPreviewTests.cpp)
   target_link_libraries(GmatQtNasaScriptPreviewTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaScriptPreviewTests GmatQt)
   add_executable(GmatQtNasaTrackingFileTests tests/NasaTrackingFileTests.cpp)
   target_link_libraries(GmatQtNasaTrackingFileTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaTrackingFileTests GmatQt)
   add_executable(GmatQtNasaUserBodySpkTests tests/NasaUserBodySpkTests.cpp)
   target_link_libraries(GmatQtNasaUserBodySpkTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaUserBodySpkTests GmatQt)
   add_executable(GmatQtNasaScientificFileTests tests/NasaScientificFileTests.cpp)
   target_link_libraries(GmatQtNasaScientificFileTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaScientificFileTests GmatQt)
   add_executable(GmatQtNasaEphemerisLocationTests tests/NasaEphemerisLocationTests.cpp)
   target_link_libraries(GmatQtNasaEphemerisLocationTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaEphemerisLocationTests GmatQt)
   add_executable(GmatQtNasaFileOutputTests tests/NasaFileOutputTests.cpp)
   target_link_libraries(GmatQtNasaFileOutputTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFileOutputTests GmatQt)
   add_executable(GmatQtNasaXyRegionZoomTests tests/NasaXyRegionZoomTests.cpp)
   target_link_libraries(GmatQtNasaXyRegionZoomTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaXyRegionZoomTests GmatQt)
   add_executable(GmatQtNasaCommandSummaryTests tests/NasaCommandSummaryTests.cpp)
   target_link_libraries(GmatQtNasaCommandSummaryTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaCommandSummaryTests GmatQt)
   add_executable(GmatQtNasaSummaryA1Tests tests/NasaSummaryA1Tests.cpp)
   target_link_libraries(GmatQtNasaSummaryA1Tests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaSummaryA1Tests GmatQt)
   add_executable(GmatQtNasaFunctionEditorControlTests tests/NasaFunctionEditorControlTests.cpp)
   target_link_libraries(GmatQtNasaFunctionEditorControlTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionEditorControlTests GmatQt)
   add_executable(GmatQtNasaSyntaxColorTests tests/NasaSyntaxColorTests.cpp)
   target_link_libraries(GmatQtNasaSyntaxColorTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaSyntaxColorTests GmatQt)
   add_executable(GmatQtNasaEditorSearchTests tests/NasaEditorSearchTests.cpp)
   target_link_libraries(GmatQtNasaEditorSearchTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaEditorSearchTests GmatQt)
   add_executable(GmatQtNasaPlotTreePositionTests tests/NasaPlotTreePositionTests.cpp)
   target_link_libraries(GmatQtNasaPlotTreePositionTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaPlotTreePositionTests GmatQt)
   add_executable(GmatQtNasaPlotReferenceDeletionTests tests/NasaPlotReferenceDeletionTests.cpp)
   target_link_libraries(GmatQtNasaPlotReferenceDeletionTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaPlotReferenceDeletionTests GmatQt)
   add_executable(GmatQtNasaPlotNoResourcesTests tests/NasaPlotNoResourcesTests.cpp)
   target_link_libraries(GmatQtNasaPlotNoResourcesTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaPlotNoResourcesTests GmatQt)
   add_executable(GmatQtNasaPenScriptPolicyTests tests/NasaPenScriptPolicyTests.cpp)
   target_link_libraries(GmatQtNasaPenScriptPolicyTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaPenScriptPolicyTests GmatQt)
   add_executable(GmatQtNasaCommandSummaryExtendedTests tests/NasaCommandSummaryExtendedTests.cpp)
   target_link_libraries(GmatQtNasaCommandSummaryExtendedTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaCommandSummaryExtendedTests GmatQt)
   add_executable(GmatQtNasaPlotCommandSummaryTests tests/NasaPlotCommandSummaryTests.cpp)
   target_link_libraries(GmatQtNasaPlotCommandSummaryTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaPlotCommandSummaryTests GmatQt)
   add_executable(GmatQtNasaMissionCommandLoadTests tests/NasaMissionCommandLoadTests.cpp)
   target_link_libraries(GmatQtNasaMissionCommandLoadTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaMissionCommandLoadTests GmatQt)
   add_executable(GmatQtNasaMissionCommandPanelLoadTests tests/NasaMissionCommandPanelLoadTests.cpp)
   target_link_libraries(GmatQtNasaMissionCommandPanelLoadTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaMissionCommandPanelLoadTests GmatQt)
   add_executable(GmatQtNasaPlotCommandLifecycleTests tests/NasaPlotCommandLifecycleTests.cpp)
   target_link_libraries(GmatQtNasaPlotCommandLifecycleTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaPlotCommandLifecycleTests GmatQt)
   add_executable(GmatQtNasaMissionCommandNameCanonicalTests tests/NasaMissionCommandNameCanonicalTests.cpp)
   target_link_libraries(GmatQtNasaMissionCommandNameCanonicalTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaMissionCommandNameCanonicalTests GmatQt)
   add_executable(GmatQtNasaMissionCommandNameTests tests/NasaMissionCommandNameTests.cpp)
   target_link_libraries(GmatQtNasaMissionCommandNameTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaMissionCommandNameTests GmatQt)
   add_executable(GmatQtNasaPlotCommandNameTests tests/NasaPlotCommandNameTests.cpp)
   target_link_libraries(GmatQtNasaPlotCommandNameTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaPlotCommandNameTests GmatQt)
   add_executable(GmatQtNasaBurnVnbAliasTests tests/NasaBurnVnbAliasTests.cpp)
   target_link_libraries(GmatQtNasaBurnVnbAliasTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaBurnVnbAliasTests GmatQt)
   add_executable(GmatQtNasaGroundTrackBodySymbolTests tests/NasaGroundTrackBodySymbolTests.cpp)
   target_link_libraries(GmatQtNasaGroundTrackBodySymbolTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaGroundTrackBodySymbolTests GmatQt)
   add_executable(GmatQtNasaPlotCommandResultTests tests/NasaPlotCommandResultTests.cpp)
   target_link_libraries(GmatQtNasaPlotCommandResultTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaPlotCommandResultTests GmatQt)
   add_executable(GmatQtNasaPlotPresentationTests tests/NasaPlotPresentationTests.cpp)
   target_link_libraries(GmatQtNasaPlotPresentationTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaPlotPresentationTests GmatQt)
   add_executable(GmatQtNasaToolbarTests tests/NasaToolbarTests.cpp)
   set_target_properties(GmatQtNasaToolbarTests PROPERTIES AUTOMOC ON)
   target_link_libraries(GmatQtNasaToolbarTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaToolbarTests GmatQt)
   add_executable(GmatQtNasaWindowMenuTests tests/NasaWindowMenuTests.cpp)
   target_link_libraries(GmatQtNasaWindowMenuTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaWindowMenuTests GmatQt)
   add_executable(GmatQtWindowTests tests/WindowTests.cpp)
   target_link_libraries(GmatQtWindowTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtMixedSolverScopeTests tests/MixedSolverScopeTests.cpp)
   target_link_libraries(GmatQtMixedSolverScopeTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtMixedSolverScopeTests GmatQt)
   add_executable(GmatQtSolverPlotTests tests/SolverPlotTests.cpp)
   target_link_libraries(GmatQtSolverPlotTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtDesktopTests tests/DesktopTests.cpp)
   target_link_libraries(GmatQtDesktopTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtHelpTests tests/HelpTests.cpp)
   target_link_libraries(GmatQtHelpTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtHelpAttachmentTests tests/HelpAttachmentTests.cpp)
   target_link_libraries(GmatQtHelpAttachmentTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtFolderRunTests tests/FolderRunTests.cpp)
   target_link_libraries(GmatQtFolderRunTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtMissionNavigationTests tests/MissionNavigationTests.cpp)
   target_link_libraries(GmatQtMissionNavigationTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtWelcomeTests tests/WelcomeTests.cpp)
   target_link_libraries(GmatQtWelcomeTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtParameterSelectionTests tests/ParameterSelectionTests.cpp)
   target_link_libraries(GmatQtParameterSelectionTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtDebuggerTests tests/DebuggerTests.cpp)
   target_link_libraries(GmatQtDebuggerTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtSpiceDiagnosticTests tests/SpiceDiagnosticTests.cpp)
   target_link_libraries(GmatQtSpiceDiagnosticTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtFileTests tests/FileTests.cpp)
   target_link_libraries(GmatQtFileTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtAxisRenameTests tests/AxisRenameTests.cpp)
   target_link_libraries(GmatQtAxisRenameTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtAxisRenameTests GmatQt)
   add_executable(GmatQtCommandGeometryTests tests/CommandGeometryTests.cpp)
   target_link_libraries(GmatQtCommandGeometryTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtCommandGeometryTests GmatQt)
   add_executable(GmatQtWhileTemplateTests tests/WhileTemplateTests.cpp)
   target_link_libraries(GmatQtWhileTemplateTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtWhileTemplateTests GmatQt)
   add_executable(GmatQtPropagationSingleStepTests tests/PropagationSingleStepTests.cpp)
   target_link_libraries(GmatQtPropagationSingleStepTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtPropagationSingleStepTests GmatQt)
   add_executable(GmatQtCameraResetTests tests/CameraResetTests.cpp)
   target_link_libraries(GmatQtCameraResetTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtCameraResetTests GmatQt)
   add_executable(GmatQtOpenFramesCameraAliasTests tests/OpenFramesCameraAliasTests.cpp)
   target_link_libraries(GmatQtOpenFramesCameraAliasTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtResourceCreationHelpTests tests/ResourceCreationHelpTests.cpp)
   target_link_libraries(GmatQtResourceCreationHelpTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtSearchRoutingTests tests/SearchRoutingTests.cpp)
   target_link_libraries(GmatQtSearchRoutingTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtReportSearchOptionTests tests/ReportSearchOptionTests.cpp)
   target_link_libraries(GmatQtReportSearchOptionTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtObjectAxesTests tests/ObjectAxesTests.cpp)
   target_link_libraries(GmatQtObjectAxesTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtObjectAxesTests GmatQt)
   add_executable(GmatQtWorkspaceReachabilityTests tests/WorkspaceReachabilityTests.cpp)
   target_link_libraries(GmatQtWorkspaceReachabilityTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtWorkspaceReachabilityTests GmatQt)
   add_executable(GmatQtPreviewLifetimeTests tests/PreviewLifetimeTests.cpp)
   target_link_libraries(GmatQtPreviewLifetimeTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtPreviewLifetimeTests GmatQt)
   add_executable(GmatQtObjectVelocityTests tests/ObjectVelocityTests.cpp)
   target_link_libraries(GmatQtObjectVelocityTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtObjectVelocityTests GmatQt)
   add_executable(GmatQtMissionLabelWriteTests tests/MissionLabelWriteTests.cpp)
   target_link_libraries(GmatQtMissionLabelWriteTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtMissionLabelWriteTests GmatQt)
   add_executable(GmatQtObjectGuidesTests tests/ObjectGuidesTests.cpp)
   target_link_libraries(GmatQtObjectGuidesTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtObjectGuidesTests GmatQt)
   add_executable(GmatQtConvertedVisibilityTests tests/ConvertedVisibilityTests.cpp)
   target_link_libraries(GmatQtConvertedVisibilityTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtConvertedVisibilityTests GmatQt)
   add_executable(GmatQtOrbitDataAvailabilityTests tests/OrbitDataAvailabilityTests.cpp)
   target_link_libraries(GmatQtOrbitDataAvailabilityTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtOrbitDataAvailabilityTests GmatQt)
   add_executable(GmatQtReceiverErrorModelTests tests/ReceiverErrorModelTests.cpp)
   target_link_libraries(GmatQtReceiverErrorModelTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtReceiverErrorModelTests GmatQt)
   add_executable(GmatQtTransmitterSolveForTests tests/TransmitterSolveForTests.cpp)
   target_link_libraries(GmatQtTransmitterSolveForTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtTransmitterSolveForTests GmatQt)
   add_executable(GmatQtModelDrawingBackendTests tests/ModelDrawingBackendTests.cpp)
   target_link_libraries(GmatQtModelDrawingBackendTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtModelDrawingBackendTests GmatQt)
   add_executable(GmatQtModelDrawingEditorTests tests/ModelDrawingEditorTests.cpp)
   target_link_libraries(GmatQtModelDrawingEditorTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtModelDrawingEditorTests GmatQt)
   add_executable(GmatQtModelDrawingRuntimeTests tests/ModelDrawingRuntimeTests.cpp)
   target_link_libraries(GmatQtModelDrawingRuntimeTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtModelDrawingRuntimeTests GmatQt)
   add_executable(GmatQtModelDrawingRenderingTests tests/ModelDrawingRenderingTests.cpp)
   target_link_libraries(GmatQtModelDrawingRenderingTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtModelDrawingRenderingTests GmatQt)
   add_executable(GmatQtPlaybackOptionsBackendTests tests/PlaybackOptionsBackendTests.cpp)
   target_link_libraries(GmatQtPlaybackOptionsBackendTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtPlaybackOptionsBackendTests GmatQt)
   add_executable(GmatQtPlaybackOptionsEditorTests tests/PlaybackOptionsEditorTests.cpp)
   target_link_libraries(GmatQtPlaybackOptionsEditorTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtPlaybackOptionsEditorTests GmatQt)
   add_executable(GmatQtPlaybackOptionsRuntimeTests tests/PlaybackOptionsRuntimeTests.cpp)
   target_link_libraries(GmatQtPlaybackOptionsRuntimeTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtPlaybackOptionsRuntimeTests GmatQt)
   add_executable(GmatQtSimulationClockTests tests/SimulationClockTests.cpp)
   target_link_libraries(GmatQtSimulationClockTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtSimulationClockTests GmatQt)
   add_executable(GmatQtEpochPlaybackRenderingTests tests/EpochPlaybackRenderingTests.cpp)
   target_link_libraries(GmatQtEpochPlaybackRenderingTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtEpochPlaybackRenderingTests GmatQt)
   add_executable(GmatQtClockArcCaptureTests tests/ClockArcCaptureTests.cpp)
   target_link_libraries(GmatQtClockArcCaptureTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtClockArcCaptureTests GmatQt)
   add_executable(GmatQtEpochPlaybackTests tests/EpochPlaybackTests.cpp)
   target_link_libraries(GmatQtEpochPlaybackTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtEpochPlaybackTests GmatQt)
   add_executable(GmatQtStarOptionsBackendTests tests/StarOptionsBackendTests.cpp)
   target_link_libraries(GmatQtStarOptionsBackendTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtStarOptionsBackendTests GmatQt)
   add_executable(GmatQtStarOptionsEditorTests tests/StarOptionsEditorTests.cpp)
   target_link_libraries(GmatQtStarOptionsEditorTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtStarOptionsEditorTests GmatQt)
   add_executable(GmatQtStarStyleRenderingTests tests/StarStyleRenderingTests.cpp)
   target_link_libraries(GmatQtStarStyleRenderingTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtSolarCoefficientUnitTests tests/SolarCoefficientUnitTests.cpp)
   target_link_libraries(GmatQtSolarCoefficientUnitTests PRIVATE GmatBase GmatUtil Qt6::Widgets)
   add_executable(GmatQtMessageWindowMetadataTests tests/MessageWindowMetadataTests.cpp)
   target_link_libraries(GmatQtMessageWindowMetadataTests PRIVATE GmatBase GmatUtil Qt6::Widgets)
   add_executable(GmatQtPlotCaptionLifecycleTests tests/PlotCaptionLifecycleTests.cpp)
   target_link_libraries(GmatQtPlotCaptionLifecycleTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtSensorMaskUnitTests tests/SensorMaskUnitTests.cpp)
   target_link_libraries(GmatQtSensorMaskUnitTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtSensorMaskUnitTests GmatQt)
   add_executable(GmatQtSensorMaskBackendTests tests/SensorMaskBackendTests.cpp)
   target_link_libraries(GmatQtSensorMaskBackendTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtSensorMaskBackendTests GmatQt)
   add_executable(GmatQtSensorMaskEditorTests tests/SensorMaskEditorTests.cpp)
   target_link_libraries(GmatQtSensorMaskEditorTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtSensorMaskEditorTests GmatQt)
   add_executable(GmatQtSensorMaskRenderingTests tests/SensorMaskRenderingTests.cpp)
   target_link_libraries(GmatQtSensorMaskRenderingTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtLastNSolverTests tests/LastNSolverTests.cpp)
   target_link_libraries(GmatQtLastNSolverTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtLastNSolverTests GmatQt)
   add_executable(GmatQtCoordinateLabelTests tests/CoordinateLabelTests.cpp)
   target_link_libraries(GmatQtCoordinateLabelTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtCoordinateLabelTests GmatQt)
   add_executable(GmatQtSegmentLabelTests tests/SegmentLabelTests.cpp)
   target_link_libraries(GmatQtSegmentLabelTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtSegmentLabelTests GmatQt)
   add_executable(GmatQtSegmentArcTests tests/SegmentArcTests.cpp)
   target_link_libraries(GmatQtSegmentArcTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtSegmentArcTests GmatQt)
   add_executable(GmatQtSegmentCameraTests tests/SegmentCameraTests.cpp)
   target_link_libraries(GmatQtSegmentCameraTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtSegmentCameraTests GmatQt)
   add_executable(GmatQtUnplottedBodyCameraTests tests/UnplottedBodyCameraTests.cpp)
   target_link_libraries(GmatQtUnplottedBodyCameraTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtUnplottedBodyCameraTests GmatQt)
   add_executable(GmatQtOpenFramesVectorTests tests/OpenFramesVectorTests.cpp)
   target_link_libraries(GmatQtOpenFramesVectorTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtOpenFramesVectorTests GmatQt)
   add_executable(GmatQtStringArrayDispatchTests tests/StringArrayDispatchTests.cpp)
   target_link_libraries(GmatQtStringArrayDispatchTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtStringArrayDispatchTests GmatQt)
   add_dependencies(GmatQtReportSearchOptionTests GmatQt)
   add_executable(GmatQtWorkflowTests tests/WorkflowTests.cpp)
   target_link_libraries(GmatQtWorkflowTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtPlotTests tests/PlotTests.cpp)
   target_link_libraries(GmatQtPlotTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtGroundTrackLayoutTests tests/GroundTrackLayoutTests.cpp)
   target_link_libraries(GmatQtGroundTrackLayoutTests PRIVATE GmatQtFrontend Qt6::Test)
   add_executable(GmatQtGroundTrackAxisLabelTests tests/GroundTrackAxisLabelTests.cpp)
   target_include_directories(GmatQtGroundTrackAxisLabelTests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
   target_link_libraries(GmatQtGroundTrackAxisLabelTests PRIVATE Qt6::Widgets)
   add_executable(GmatQtGroundTrackRegionZoomTests tests/GroundTrackRegionZoomTests.cpp)
   target_link_libraries(GmatQtGroundTrackRegionZoomTests PRIVATE GmatQtFrontend Qt6::Test)
   add_executable(GmatQtGroundMapOverlayTests tests/GroundMapOverlayTests.cpp)
   target_link_libraries(GmatQtGroundMapOverlayTests PRIVATE GmatQtFrontend Qt6::Test)
   add_executable(GmatQtPlacePickerTests tests/PlacePickerTests.cpp)
   target_link_libraries(GmatQtPlacePickerTests PRIVATE GmatQtFrontend Qt6::Test)
   add_executable(GmatQtSatelliteImportTests tests/SatelliteImportTests.cpp
      ../../plugins/TLEPropagatorPlugin/src/propagator/TLEReader.cpp
      ../../plugins/TLEPropagatorPlugin/src/propagator/TLEData.cpp)
   target_include_directories(GmatQtSatelliteImportTests PRIVATE "${CSPICE_DIR}/include" "${PROJECT_SOURCE_DIR}/plugins/TLEPropagatorPlugin/src/propagator")
   target_link_libraries(GmatQtSatelliteImportTests PRIVATE GmatQtFrontend Qt6::Test optimized ${CSPICE_LIB} debug ${CSPICE_LIB_DEBUG})
   add_dependencies(GmatQtSatelliteImportTests GmatQt)
   add_executable(GmatQtSatelliteCatalogTests tests/SatelliteCatalogTests.cpp)
   target_link_libraries(GmatQtSatelliteCatalogTests PRIVATE GmatQtFrontend Qt6::Test)
   add_executable(GmatQtSpaceTrackAccountTests tests/SpaceTrackAccountTests.cpp)
   target_link_libraries(GmatQtSpaceTrackAccountTests PRIVATE GmatQtFrontend Qt6::Test)
   add_executable(GmatQtNavigationTreeTests tests/NavigationTreeTests.cpp NavigationTree.cpp)
   target_include_directories(GmatQtNavigationTreeTests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
   target_link_libraries(GmatQtNavigationTreeTests PRIVATE Qt6::Widgets Qt6::Test)
   add_executable(GmatQtSatelliteWorkflowTests tests/SatelliteWorkflowTests.cpp)
   target_link_libraries(GmatQtSatelliteWorkflowTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtSatelliteWorkflowTests GmatQt)
   add_executable(GmatQtSummaryDragTests tests/SummaryDragTests.cpp)
   target_link_libraries(GmatQtSummaryDragTests PRIVATE GmatQtFrontend Qt6::Test)
   add_executable(GmatQtWorkspaceNavigationTests tests/WorkspaceNavigationTests.cpp)
   target_link_libraries(GmatQtWorkspaceNavigationTests PRIVATE GmatQtFrontend Qt6::Test)
   add_executable(GmatQtUxReviewFixesTests tests/UxReviewFixesTests.cpp)
   target_link_libraries(GmatQtUxReviewFixesTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtUxReviewFixesTests GmatQt)
   add_executable(GmatQtWindowControlContrastTests tests/WindowControlContrastTests.cpp WorkspaceTabs.cpp)
   target_include_directories(GmatQtWindowControlContrastTests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
   target_link_libraries(GmatQtWindowControlContrastTests PRIVATE Qt6::Widgets Qt6::Test)
   add_executable(GmatQtContextCopyTests tests/ContextCopyTests.cpp)
   target_link_libraries(GmatQtContextCopyTests PRIVATE GmatQtFrontend Qt6::Test)
   add_executable(GmatQtClipboardPasteTests tests/ClipboardPasteTests.cpp)
   target_link_libraries(GmatQtClipboardPasteTests PRIVATE GmatQtFrontend Qt6::Test)
   add_executable(GmatQtPlotToolbarTests tests/PlotToolbarTests.cpp)
   target_link_libraries(GmatQtPlotToolbarTests PRIVATE GmatQtFrontend Qt6::Test)
   add_executable(GmatQtSharedPlaybackTests tests/SharedPlaybackTests.cpp)
   target_link_libraries(GmatQtSharedPlaybackTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtSharedPlaybackTests GmatQt)
   add_executable(GmatQtSharedPlaybackAccessibilityTests tests/SharedPlaybackAccessibilityTests.cpp)
   target_link_libraries(GmatQtSharedPlaybackAccessibilityTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtSharedPlaybackAccessibilityTests GmatQt)
   add_executable(GmatQtAttitudeUnitTests tests/AttitudeUnitTests.cpp)
   target_link_libraries(GmatQtAttitudeUnitTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtAttitudeUnitTests GmatQt)
   add_executable(GmatQtInterpolatedPlaybackTests tests/InterpolatedPlaybackTests.cpp)
   target_link_libraries(GmatQtInterpolatedPlaybackTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtInterpolatedPlaybackTests GmatQt)
   add_executable(GmatQtSkyControlsTests tests/SkyControlsTests.cpp)
   target_link_libraries(GmatQtSkyControlsTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtSkyControlsTests GmatQt)
   add_executable(GmatQtResourceCreationDefaultsTests tests/ResourceCreationDefaultsTests.cpp)
   target_link_libraries(GmatQtResourceCreationDefaultsTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtResourceCreationDefaultsTests GmatQt)
   add_executable(GmatQtOrbitViewCreationDefaultsTests tests/OrbitViewCreationDefaultsTests.cpp)
   target_link_libraries(GmatQtOrbitViewCreationDefaultsTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtCoordinateCreationTests tests/CoordinateCreationTests.cpp)
   target_link_libraries(GmatQtCoordinateCreationTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtCoordinateCreationTests GmatQt)
   add_executable(GmatQtChemicalTankApplyTests tests/ChemicalTankApplyTests.cpp)
   target_link_libraries(GmatQtChemicalTankApplyTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtChemicalTankApplyTests GmatQt)
   add_executable(GmatQtPropSetupApplyTests tests/PropSetupApplyTests.cpp)
   target_link_libraries(GmatQtPropSetupApplyTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtPropSetupApplyTests GmatQt)
   add_executable(GmatQtPropSetupCreationTests tests/PropSetupCreationTests.cpp)
   target_link_libraries(GmatQtPropSetupCreationTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtPropSetupCreationTests GmatQt)
   add_executable(GmatQtBurnOriginTests tests/BurnOriginTests.cpp)
   target_link_libraries(GmatQtBurnOriginTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtBurnOriginTests GmatQt)
   add_executable(GmatQtResourceRenameTests tests/ResourceRenameTests.cpp)
   target_link_libraries(GmatQtResourceRenameTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtResourceRenameTests GmatQt)
   add_executable(GmatQtResourceCloneTests tests/ResourceCloneTests.cpp)
   target_link_libraries(GmatQtResourceCloneTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtResourceCloneTests GmatQt)
   add_executable(GmatQtCloneIncludeTests tests/CloneIncludeTests.cpp)
   target_link_libraries(GmatQtCloneIncludeTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtCloneIncludeTests GmatQt)
   add_executable(GmatQtCloneSelfReferenceTests tests/CloneSelfReferenceTests.cpp)
   target_link_libraries(GmatQtCloneSelfReferenceTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtCloneSelfReferenceTests GmatQt)
   set(clone_current_source "${CMAKE_CURRENT_BINARY_DIR}/clone-current-reference/CloneAll.cpp")
   set(clone_current_receipt "${CMAKE_CURRENT_BINARY_DIR}/clone-current-reference/CloneAll.json")
   add_custom_command(OUTPUT "${clone_current_source}" "${clone_current_receipt}"
      COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/GenerateCloneCurrentReferenceWitness.py"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCloneAllTests.cpp" "${clone_current_source}" "${clone_current_receipt}"
      DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCloneAllTests.cpp"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/GenerateCloneCurrentReferenceWitness.py" VERBATIM)
   set_source_files_properties("${clone_current_source}" PROPERTIES HEADER_FILE_ONLY TRUE)
   add_executable(GmatQtCloneCurrentReferenceTests tests/CloneCurrentReferenceTests.cpp
      "${clone_current_source}")
   target_link_libraries(GmatQtCloneCurrentReferenceTests PRIVATE GmatQtFrontend Qt6::Test)
   target_include_directories(GmatQtCloneCurrentReferenceTests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/tests" "${CMAKE_CURRENT_BINARY_DIR}")
   add_dependencies(GmatQtCloneCurrentReferenceTests GmatQt)
   add_executable(GmatQtWorksheetOrbitAccessTests tests/WorksheetOrbitAccessTests.cpp)
   target_link_libraries(GmatQtWorksheetOrbitAccessTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtWorksheetOrbitAccessTests GmatQt)
   add_executable(GmatQtWorksheetOrbitBodyAccessTests tests/WorksheetOrbitBodyAccessTests.cpp)
   target_link_libraries(GmatQtWorksheetOrbitBodyAccessTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtWorksheetOrbitBodyAccessTests GmatQt)
   add_executable(GmatQtAnomalyBodyWriteTests tests/AnomalyBodyWriteTests.cpp)
   target_link_libraries(GmatQtAnomalyBodyWriteTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtAnomalyBodyWriteTests GmatQt)
   add_executable(GmatQtHyperbolicAnomalyWriteTests tests/HyperbolicAnomalyWriteTests.cpp)
   target_link_libraries(GmatQtHyperbolicAnomalyWriteTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtHyperbolicAnomalyWriteTests GmatQt)
   add_executable(GmatQtFunctionBackendCommandTests tests/FunctionBackendCommandTests.cpp)
   target_link_libraries(GmatQtFunctionBackendCommandTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtFunctionBackendCommandTests GmatQt)
   add_executable(GmatHyperbolicAnomalyFrameTests tests/HyperbolicAnomalyFrameTests.cpp)
   target_link_libraries(GmatHyperbolicAnomalyFrameTests PRIVATE GmatBase GmatUtil Qt6::Core)
   add_executable(GmatQtAchieveScalarFamilyTests tests/AchieveScalarFamilyTests.cpp)
   target_link_libraries(GmatQtAchieveScalarFamilyTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtAchieveScalarFamilyTests GmatQt)
   add_executable(GmatQtUnifiedResourceTests tests/UnifiedResourceTests.cpp)
   target_link_libraries(GmatQtUnifiedResourceTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtUnifiedResourceTests GmatQt)
   add_executable(GmatQtResourceVisibilityTests tests/ResourceVisibilityTests.cpp)
   target_link_libraries(GmatQtResourceVisibilityTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtResourceVisibilityTests GmatQt)
   add_executable(GmatQtMissionTests tests/MissionTests.cpp)
   target_link_libraries(GmatQtMissionTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtCompatibilityTests tests/CompatibilityTests.cpp)
   target_link_libraries(GmatQtCompatibilityTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtAtmosphereTests tests/AtmosphereTests.cpp)
   add_executable(GmatQtMarsGramControlsTests tests/MarsGramControlsTests.cpp)
   target_link_libraries(GmatQtMarsGramControlsTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtMarsGramControlsTests GmatQt)
   target_link_libraries(GmatQtAtmosphereTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtForceSourceTests tests/ForceSourceTests.cpp)
   target_link_libraries(GmatQtForceSourceTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtForceSourceTests GmatQt)
   add_executable(GmatQtForceSelectorTests tests/ForceSelectorTests.cpp)
   target_link_libraries(GmatQtForceSelectorTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtForceSelectorTests GmatQt)
   add_executable(GmatQtGravityBodyTests tests/GravityBodyTests.cpp)
   target_link_libraries(GmatQtGravityBodyTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtGravityBodyTests GmatQt)
   add_executable(GmatQtMarsGravityTests tests/MarsGravityTests.cpp)
   target_link_libraries(GmatQtMarsGravityTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtMarsGravityTests GmatQt)
   add_executable(GmatQtImplicitGravityTests tests/ImplicitGravityTests.cpp)
   target_link_libraries(GmatQtImplicitGravityTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtImplicitGravityTests GmatQt)
   add_executable(GmatQtStationTests tests/StationTests.cpp)
   target_link_libraries(GmatQtStationTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtCustomFovControlsTests tests/CustomFovControlsTests.cpp)
   target_link_libraries(GmatQtCustomFovControlsTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtCustomFovControlsTests GmatQt)
   add_executable(GmatQtCustomFovPathsTests tests/CustomFovPathsTests.cpp)
   target_link_libraries(GmatQtCustomFovPathsTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtCustomFovPathsTests GmatQt)
   add_executable(GmatQtRegionTests tests/RegionWorkflowTests.cpp)
   target_link_libraries(GmatQtRegionTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtRegionTests GmatQt)
   add_executable(GmatQtNasaContactOccultationTests tests/NasaContactOccultationTests.cpp)
   target_link_libraries(GmatQtNasaContactOccultationTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaContactOccultationTests GmatQt EventLocator)
   add_executable(GmatQtNasaMultiTargetContactTests tests/NasaMultiTargetContactTests.cpp)
   target_link_libraries(GmatQtNasaMultiTargetContactTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaMultiTargetContactTests GmatQt EventLocator)
   add_executable(GmatQtMultiTargetContactParameterTests tests/MultiTargetContactParameterTests.cpp)
   target_link_libraries(GmatQtMultiTargetContactParameterTests PRIVATE GmatQtFrontend EventLocator)
   target_include_directories(GmatQtMultiTargetContactParameterTests PRIVATE "${CSPICE_DIR}/include"
      "${PROJECT_SOURCE_DIR}/plugins/EventLocatorPlugin/src/base/include"
      "${PROJECT_SOURCE_DIR}/plugins/EventLocatorPlugin/src/base/locator"
      "${PROJECT_SOURCE_DIR}/plugins/EventLocatorPlugin/src/base/event")
   add_dependencies(GmatQtMultiTargetContactParameterTests GmatQt)
   add_executable(GmatQtNasaContactResultTests tests/NasaContactResultTests.cpp)
   target_link_libraries(GmatQtNasaContactResultTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaContactResultTests GmatQt EventLocator)
   add_executable(GmatQtNasaEclipseLightTimeTests tests/NasaEclipseLightTimeTests.cpp)
   target_link_libraries(GmatQtNasaEclipseLightTimeTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaEclipseLightTimeTests GmatQt EventLocator)
   add_executable(GmatQtNasaEclipseResultTests tests/NasaEclipseResultTests.cpp)
   target_link_libraries(GmatQtNasaEclipseResultTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaEclipseResultTests GmatQt EventLocator)
   add_executable(GmatQtEventLocatorTests tests/EventLocatorTests.cpp)
   target_link_libraries(GmatQtEventLocatorTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtEventLocatorCreationTests tests/EventLocatorCreationTests.cpp)
   target_link_libraries(GmatQtEventLocatorCreationTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtEventLocatorCreationTests GmatQt)
   add_executable(GmatQtOwnedPlotBatchTests tests/OwnedPlotBatchTests.cpp)
   target_link_libraries(GmatQtOwnedPlotBatchTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtOwnedPlotBatchTests GmatQt)
   add_executable(GmatQtBulirschControlsTests tests/BulirschControlsTests.cpp)
   target_link_libraries(GmatQtBulirschControlsTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtBulirschControlsTests GmatQt)
   add_executable(GmatQtPlotSetupTests tests/PlotSetupTests.cpp)
   target_link_libraries(GmatQtPlotSetupTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtOrbitSetupTests tests/OrbitSetupTests.cpp)
   target_link_libraries(GmatQtOrbitSetupTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtThrusterTests tests/ThrusterTests.cpp)
   target_link_libraries(GmatQtThrusterTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtBurnTests tests/BurnTests.cpp)
   target_link_libraries(GmatQtBurnTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtNasaEphemerisDirectionTests tests/NasaEphemerisDirectionTests.cpp)
   target_link_libraries(GmatQtNasaEphemerisDirectionTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaEphemerisDirectionTests GmatQt)
   add_executable(GmatQtNasaInterpolatorOrderTests tests/NasaInterpolatorOrderTests.cpp)
   target_link_libraries(GmatQtNasaInterpolatorOrderTests PRIVATE GmatQtFrontend Qt6::Test)
   add_executable(GmatQtNotAKnotColdCopyTests tests/NotAKnotColdCopyTests.cpp)
   target_link_libraries(GmatQtNotAKnotColdCopyTests PRIVATE GmatQtFrontend)
   if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
      # A release compiler may incidentally zero unused scalar cache storage.
      # Compile the actual implementation locally without optimization so the
      # poisoned cold-copy diagnostic can expose missing initialization.
      add_executable(GmatQtNotAKnotColdInitializationTests tests/NotAKnotColdCopyTests.cpp
         ../gmatutil/util/interpolator/NotAKnotInterpolator.cpp)
      target_link_libraries(GmatQtNotAKnotColdInitializationTests PRIVATE GmatQtFrontend)
      target_compile_options(GmatQtNotAKnotColdInitializationTests PRIVATE -O0)
   endif()
   add_executable(GmatQtNasaInterfaceDeliveryTests tests/NasaInterfaceDeliveryTests.cpp)
   target_link_libraries(GmatQtNasaInterfaceDeliveryTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaInterfaceDeliveryTests GmatQt GmatConsole)
   add_executable(GmatQtNasaSpkOutputTests tests/NasaSpkOutputTests.cpp)
   target_link_libraries(GmatQtNasaSpkOutputTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaSpkOutputTests GmatQt)
   add_executable(GmatQtNasaBatchEphemerisTests tests/NasaBatchEphemerisTests.cpp)
   add_executable(GmatQtNasaBatchModeTests tests/NasaBatchModeTests.cpp)
   add_executable(GmatQtNasaBatchFormatTests tests/NasaBatchFormatTests.cpp)
   add_executable(GmatQtNasaBatchSpkTests tests/NasaBatchSpkTests.cpp)
   add_executable(GmatQtNasaFilterFormatTests tests/NasaFilterFormatTests.cpp)
   target_link_libraries(GmatQtNasaFilterFormatTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFilterFormatTests GmatQt)
   target_link_libraries(GmatQtNasaBatchSpkTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaBatchSpkTests GmatQt)
   target_link_libraries(GmatQtNasaBatchFormatTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaBatchFormatTests GmatQt)
   target_link_libraries(GmatQtNasaBatchModeTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaBatchModeTests GmatQt)
   target_link_libraries(GmatQtNasaBatchEphemerisTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaBatchEphemerisTests GmatQt)
   add_executable(GmatQtNasaNestedBatchTests tests/NasaNestedBatchTests.cpp)
   target_include_directories(GmatQtNasaNestedBatchTests PRIVATE $<TARGET_PROPERTY:GmatEstimation,INCLUDE_DIRECTORIES>)
   target_link_libraries(GmatQtNasaNestedBatchTests PRIVATE GmatQtFrontend Qt6::Test GmatEstimation)
   add_dependencies(GmatQtNasaNestedBatchTests GmatQt)
   add_executable(GmatQtNasaFunctionNavigationScopeTests tests/NasaFunctionNavigationScopeTests.cpp)
   target_link_libraries(GmatQtNasaFunctionNavigationScopeTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionNavigationScopeTests GmatQt)
   add_executable(GmatQtNasaFunctionResourceCensusTests tests/NasaFunctionResourceCensusTests.cpp)
   target_link_libraries(GmatQtNasaFunctionResourceCensusTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionResourceCensusTests GmatQt)
   add_executable(GmatQtNasaFunctionParameterRolesTests tests/NasaFunctionParameterRolesTests.cpp)
   target_link_libraries(GmatQtNasaFunctionParameterRolesTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionParameterRolesTests GmatQt)
   add_executable(GmatQtNasaFunctionVectorResourceTests tests/NasaFunctionVectorResourceTests.cpp)
   target_link_libraries(GmatQtNasaFunctionVectorResourceTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionVectorResourceTests GmatQt)
   add_executable(GmatQtNasaFunctionGlobalResourceTests tests/NasaFunctionGlobalResourceTests.cpp)
   target_link_libraries(GmatQtNasaFunctionGlobalResourceTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionGlobalResourceTests GmatQt)
   add_executable(GmatQtNasaFunctionGlobalArrayTests tests/NasaFunctionGlobalArrayTests.cpp)
   target_link_libraries(GmatQtNasaFunctionGlobalArrayTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionGlobalArrayTests GmatQt)
   add_executable(GmatQtNasaFunctionResourceMetadataTests tests/NasaFunctionResourceMetadataTests.cpp)
   target_link_libraries(GmatQtNasaFunctionResourceMetadataTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionResourceMetadataTests GmatQt)
   add_executable(GmatQtNasaFunctionRemainingResourceTests tests/NasaFunctionRemainingResourceTests.cpp)
   target_link_libraries(GmatQtNasaFunctionRemainingResourceTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionRemainingResourceTests GmatQt)
   add_executable(GmatFunctionResourceCopyTests tests/FunctionResourceCopyTests.cpp)
   target_link_libraries(GmatFunctionResourceCopyTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatFunctionResourceCopyTests GmatQt)
   add_executable(GmatQtNasaFunctionOwnedNamedTests tests/NasaFunctionOwnedNamedTests.cpp)
   target_link_libraries(GmatQtNasaFunctionOwnedNamedTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionOwnedNamedTests GmatQt)
   add_executable(GmatAttitudeResourceCopyTests tests/AttitudeResourceCopyTests.cpp)
   target_link_libraries(GmatAttitudeResourceCopyTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatAttitudeResourceCopyTests GmatQt)
   add_executable(GmatMathNodeCloneTests tests/MathNodeCloneTests.cpp)
   target_link_libraries(GmatMathNodeCloneTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatMathNodeCloneTests GmatQt)
   add_executable(GmatQtNasaFunctionMathResourceTests tests/NasaFunctionMathResourceTests.cpp)
   target_link_libraries(GmatQtNasaFunctionMathResourceTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionMathResourceTests GmatQt)
   add_executable(GmatQtNasaFunctionBuiltinScopeTests tests/NasaFunctionBuiltinScopeTests.cpp)
   target_link_libraries(GmatQtNasaFunctionBuiltinScopeTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionBuiltinScopeTests GmatQt)
   set(GMAT_BUILTIN_SCOPE_PRIVATE_OEM "${CMAKE_CURRENT_SOURCE_DIR}/tests/function-builtin-scope/private-endpoints.oem")
   set(GMAT_BUILTIN_SCOPE_CALLER_OEM "${CMAKE_CURRENT_SOURCE_DIR}/tests/function-builtin-scope/caller-endpoints.oem")
   configure_file(tests/NasaFunctionBuiltinScopeCases.json.in NasaFunctionBuiltinScopeCases.json @ONLY)
   add_executable(GmatQtNasaFunctionBuiltinAutomaticGlobalTests tests/NasaFunctionBuiltinAutomaticGlobalTests.cpp)
   target_link_libraries(GmatQtNasaFunctionBuiltinAutomaticGlobalTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionBuiltinAutomaticGlobalTests GmatQt)
   configure_file(tests/NasaFunctionBuiltinAutomaticGlobalCases.json.in NasaFunctionBuiltinAutomaticGlobalCases.json @ONLY)
   add_executable(GmatQtNasaFunctionAutomaticGmatHelperTests tests/NasaFunctionAutomaticGmatHelperTests.cpp)
   target_link_libraries(GmatQtNasaFunctionAutomaticGmatHelperTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionAutomaticGmatHelperTests GmatQt)
   add_executable(GmatQtNasaFunctionAutomaticReferenceTests tests/NasaFunctionAutomaticReferenceTests.cpp)
   target_link_libraries(GmatQtNasaFunctionAutomaticReferenceTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionAutomaticReferenceTests GmatQt)
   add_executable(GmatQtNasaFunctionBodyTests tests/NasaFunctionBodyTests.cpp)
   target_link_libraries(GmatQtNasaFunctionBodyTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionBodyTests GmatQt)
   add_executable(GmatQtNasaFunctionOwnedScopeTests tests/NasaFunctionOwnedScopeTests.cpp)
   target_link_libraries(GmatQtNasaFunctionOwnedScopeTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionOwnedScopeTests GmatQt)
   add_executable(GmatQtNasaFunctionOwnedTypeTests tests/NasaFunctionOwnedTypeTests.cpp)
   target_include_directories(GmatQtNasaFunctionOwnedTypeTests PRIVATE "${CSPICE_DIR}/include")
   target_link_libraries(GmatQtNasaFunctionOwnedTypeTests PRIVATE GmatQtFrontend Qt6::Test optimized ${CSPICE_LIB} debug ${CSPICE_LIB_DEBUG})
   add_dependencies(GmatQtNasaFunctionOwnedTypeTests GmatQt)
   # Plugins are configured after src; this plugin option defaults to ON.
   if(NOT DEFINED PLUGIN_EPHEMPROPAGATOR OR PLUGIN_EPHEMPROPAGATOR)
      add_executable(GmatCode500EpochInterpolationTests tests/Code500EpochInterpolationTests.cpp)
      target_include_directories(GmatCode500EpochInterpolationTests PRIVATE
         "${PROJECT_SOURCE_DIR}/plugins/EphemPropagatorPlugin/src/base/propagator"
         "${PROJECT_SOURCE_DIR}/plugins/EphemPropagatorPlugin/src/base/include")
      target_link_libraries(GmatCode500EpochInterpolationTests PRIVATE GmatBase GmatUtil EphemPropagator Qt6::Core)
   endif()
   add_executable(GmatOemSegmentCoverageTests tests/OemSegmentCoverageTests.cpp)
   target_link_libraries(GmatOemSegmentCoverageTests PRIVATE GmatUtil Qt6::Core)
   add_executable(GmatTextEphemerisEpochTests tests/TextEphemerisEpochTests.cpp)
   target_link_libraries(GmatTextEphemerisEpochTests PRIVATE GmatUtil Qt6::Core)
   add_executable(GmatOemWriterRecordSupportTests tests/OemWriterRecordSupportTests.cpp)
   target_link_libraries(GmatOemWriterRecordSupportTests PRIVATE GmatUtil Qt6::Core)
   add_executable(GmatOemCreationClockTests tests/OemCreationClockTests.cpp)
   target_link_libraries(GmatOemCreationClockTests PRIVATE GmatUtil Qt6::Core)
   add_executable(GmatOemB1TextTests tests/OemB1TextTests.cpp)
   target_link_libraries(GmatOemB1TextTests PRIVATE GmatUtil Qt6::Core)
   add_executable(GmatOemFileInvariantTests tests/OemFileInvariantTests.cpp)
   target_link_libraries(GmatOemFileInvariantTests PRIVATE GmatUtil Qt6::Core)
   add_executable(GmatStmReadOnlyContractTests tests/StmReadOnlyContractTests.cpp)
   target_link_libraries(GmatStmReadOnlyContractTests PRIVATE GmatBase GmatUtil Qt6::Core)
   add_executable(GmatStmFrameReferenceTests tests/StmFrameReferenceTests.cpp)
   target_link_libraries(GmatStmFrameReferenceTests PRIVATE GmatBase GmatUtil Qt6::Core)
   add_executable(GmatStmDomainAtomicityTests tests/StmDomainAtomicityTests.cpp)
   target_link_libraries(GmatStmDomainAtomicityTests PRIVATE GmatBase GmatUtil Qt6::Core)
   add_executable(GmatStmFrameMissionTests tests/StmFrameMissionTests.cpp)
   target_link_libraries(GmatStmFrameMissionTests PRIVATE GmatBase GmatUtil Qt6::Core)
   add_executable(GmatStmBaseAlignmentTests tests/StmBaseAlignmentTests.cpp)
   target_link_libraries(GmatStmBaseAlignmentTests PRIVATE GmatBase GmatUtil Qt6::Core)
   add_executable(GmatStmFunctionFrameTests tests/StmFunctionFrameTests.cpp)
   target_link_libraries(GmatStmFunctionFrameTests PRIVATE GmatBase GmatUtil Qt6::Core)
   add_executable(GmatStmSolverFrameTests tests/StmSolverFrameTests.cpp)
   target_link_libraries(GmatStmSolverFrameTests PRIVATE GmatBase GmatUtil Qt6::Core)
   add_executable(GmatStmFunctionRecoveryTests tests/StmFunctionRecoveryTests.cpp)
   target_link_libraries(GmatStmFunctionRecoveryTests PRIVATE GmatBase GmatUtil Qt6::Core)
   add_executable(GmatStmOwnerFrameTests tests/StmOwnerFrameTests.cpp)
   target_link_libraries(GmatStmOwnerFrameTests PRIVATE GmatBase GmatUtil Qt6::Core)
   add_executable(GmatStmHarmonicFrameTests tests/StmHarmonicFrameTests.cpp)
   target_link_libraries(GmatStmHarmonicFrameTests PRIVATE GmatBase GmatUtil Qt6::Core)
   add_executable(GmatStmHigherZonalFrameTests tests/StmHigherZonalFrameTests.cpp)
   target_link_libraries(GmatStmHigherZonalFrameTests PRIVATE GmatBase GmatUtil Qt6::Core)
   add_executable(GmatStmTesseralFrameTests tests/StmTesseralFrameTests.cpp)
   target_link_libraries(GmatStmTesseralFrameTests PRIVATE GmatBase GmatUtil Qt6::Core)
   add_executable(GmatStmRelativisticFrameTests tests/StmRelativisticFrameTests.cpp)
   target_link_libraries(GmatStmRelativisticFrameTests PRIVATE GmatBase GmatUtil Qt6::Core)
   add_executable(GmatStmSrpFrameTests tests/StmSrpFrameTests.cpp)
   target_link_libraries(GmatStmSrpFrameTests PRIVATE GmatBase GmatUtil Qt6::Core)
   add_executable(GmatQtDefaultBodyCopyTests tests/DefaultBodyCopyTests.cpp)
   target_link_libraries(GmatQtDefaultBodyCopyTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtDefaultBodyCopyTests GmatQt)
   add_executable(GmatQtUserBodyCloneRecoveryTests tests/UserBodyCloneRecoveryTests.cpp)
   target_link_libraries(GmatQtUserBodyCloneRecoveryTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtUserBodyCloneRecoveryTests GmatQt)
   add_executable(GmatQtCloneCatalogCompletionTests tests/CloneCatalogCompletionTests.cpp)
   target_link_libraries(GmatQtCloneCatalogCompletionTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtCloneCatalogCompletionTests GmatQt)
   add_executable(GmatQtFunctionBracketBoundaryTests tests/FunctionBracketBoundaryTests.cpp)
   target_link_libraries(GmatQtFunctionBracketBoundaryTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtFunctionBracketBoundaryTests GmatQt)
   add_executable(GmatEphemerisConvergenceTests tests/EphemerisConvergenceTests.cpp)
   target_link_libraries(GmatEphemerisConvergenceTests PRIVATE GmatBase GmatUtil Qt6::Core)
   add_executable(GmatCommandContextGapTests tests/CommandContextGapTests.cpp)
   target_link_libraries(GmatCommandContextGapTests PRIVATE GmatBase GmatUtil Qt6::Core)
   add_executable(GmatStmOwnerFunctionTests tests/StmOwnerFunctionTests.cpp)
   target_link_libraries(GmatStmOwnerFunctionTests PRIVATE GmatBase GmatUtil Qt6::Core)
   add_executable(GmatOemNumericFieldsTests tests/OemNumericFieldsTests.cpp)
   target_link_libraries(GmatOemNumericFieldsTests PRIVATE GmatBase GmatUtil Qt6::Core)
   add_executable(GmatNestedSolverValidationTests tests/NestedSolverValidationTests.cpp)
   target_link_libraries(GmatNestedSolverValidationTests PRIVATE GmatBase GmatUtil Qt6::Core)
   add_executable(GmatCustomFovNativePathsTests tests/CustomFovNativePathsTests.cpp)
   target_link_libraries(GmatCustomFovNativePathsTests PRIVATE GmatBase GmatUtil Qt6::Core)
   add_executable(GmatOptimizerEndTargetTests tests/OptimizerEndTargetTests.cpp)
   target_link_libraries(GmatOptimizerEndTargetTests PRIVATE GmatBase GmatUtil Qt6::Core)
   add_executable(GmatAchieveConstantGoalTests tests/AchieveConstantGoalTests.cpp)
   target_link_libraries(GmatAchieveConstantGoalTests PRIVATE GmatBase GmatUtil Qt6::Core)
   add_executable(GmatOrbitParameterEpochTests tests/OrbitParameterEpochTests.cpp)
   target_link_libraries(GmatOrbitParameterEpochTests PRIVATE GmatBase GmatUtil Qt6::Core)
   add_executable(GmatPlanetBplaneSampleTests tests/PlanetBplaneSampleTests.cpp)
   target_link_libraries(GmatPlanetBplaneSampleTests PRIVATE GmatBase GmatUtil Qt6::Core)
   add_executable(GmatVaryLiteralControlTests tests/VaryLiteralControlTests.cpp)
   target_link_libraries(GmatVaryLiteralControlTests PRIVATE GmatBase GmatUtil Qt6::Core)
   add_executable(GmatAchieveOperandRoleTests tests/AchieveOperandRoleTests.cpp)
   target_link_libraries(GmatAchieveOperandRoleTests PRIVATE GmatBase GmatUtil Qt6::Core)
   add_executable(GmatConstraintOperandRoleTests tests/ConstraintOperandRoleTests.cpp)
   target_link_libraries(GmatConstraintOperandRoleTests PRIVATE GmatBase GmatUtil Qt6::Core)
   add_executable(GmatMatlabServiceResourceTests tests/MatlabServiceResourceTests.cpp)
   target_link_libraries(GmatMatlabServiceResourceTests PRIVATE GmatQtFrontend Qt6::Core)
   add_executable(GmatEphemerisCountPolicyTests tests/EphemerisCountPolicyTests.cpp)
   target_include_directories(GmatEphemerisCountPolicyTests PRIVATE "${CSPICE_DIR}/include")
   target_link_libraries(GmatEphemerisCountPolicyTests PRIVATE GmatBase GmatUtil Qt6::Core optimized ${CSPICE_LIB} debug ${CSPICE_LIB_DEBUG})
   add_executable(GmatOrbitOriginEpochTests tests/OrbitOriginEpochTests.cpp)
   target_link_libraries(GmatOrbitOriginEpochTests PRIVATE GmatBase GmatUtil Qt6::Core)
   add_executable(GmatQtAchieveConstantGoalTests tests/AchieveConstantGoalGuiTests.cpp)
   target_link_libraries(GmatQtAchieveConstantGoalTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtAchieveConstantGoalTests GmatQt)
   add_executable(GmatQtNasaSolverControlSummaryTests tests/NasaSolverControlSummaryTests.cpp)
   target_link_libraries(GmatQtNasaSolverControlSummaryTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtNasaSolverControlSummaryTests GmatQt)
   add_executable(GmatOemOutputTimeWriterTests tests/OemOutputTimeWriterTests.cpp)
   target_link_libraries(GmatOemOutputTimeWriterTests PRIVATE GmatBase GmatUtil Qt6::Core)
   add_executable(GmatQtNasaFunctionParameterBindingTests tests/NasaFunctionParameterBindingTests.cpp)
   target_link_libraries(GmatQtNasaFunctionParameterBindingTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionParameterBindingTests GmatQt)
   add_executable(GmatQtNasaFunctionSpacecraftFieldBindingTests tests/NasaFunctionSpacecraftFieldBindingTests.cpp)
   target_link_libraries(GmatQtNasaFunctionSpacecraftFieldBindingTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionSpacecraftFieldBindingTests GmatQt)
   add_executable(GmatQtNasaFunctionBurnParameterBindingTests tests/NasaFunctionBurnParameterBindingTests.cpp)
   target_link_libraries(GmatQtNasaFunctionBurnParameterBindingTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionBurnParameterBindingTests GmatQt)
   add_executable(GmatQtNasaFunctionFiniteBurnBindingTests tests/NasaFunctionFiniteBurnBindingTests.cpp)
   target_link_libraries(GmatQtNasaFunctionFiniteBurnBindingTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionFiniteBurnBindingTests GmatQt)
   add_executable(GmatQtNasaFiniteBurnReadOnlyTests tests/NasaFiniteBurnReadOnlyTests.cpp)
   target_link_libraries(GmatQtNasaFiniteBurnReadOnlyTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFiniteBurnReadOnlyTests GmatQt)
   add_executable(GmatQtNasaFunctionSolverParameterBindingTests tests/NasaFunctionSolverParameterBindingTests.cpp)
   target_link_libraries(GmatQtNasaFunctionSolverParameterBindingTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionSolverParameterBindingTests GmatQt)
   add_executable(GmatQtNasaFunctionHardwareParameterBindingTests tests/NasaFunctionHardwareParameterBindingTests.cpp)
   target_link_libraries(GmatQtNasaFunctionHardwareParameterBindingTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionHardwareParameterBindingTests GmatQt)
   add_executable(GmatQtNasaFunctionVectorAssignmentTests tests/NasaFunctionVectorAssignmentTests.cpp)
   target_link_libraries(GmatQtNasaFunctionVectorAssignmentTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionVectorAssignmentTests GmatQt)
   add_executable(GmatQtNasaFunctionSpecialOrbitBindingTests tests/NasaFunctionSpecialOrbitBindingTests.cpp)
   target_link_libraries(GmatQtNasaFunctionSpecialOrbitBindingTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionSpecialOrbitBindingTests GmatQt)
   add_executable(GmatQtNasaFunctionEnvironmentBindingTests tests/NasaFunctionEnvironmentBindingTests.cpp)
   target_link_libraries(GmatQtNasaFunctionEnvironmentBindingTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionEnvironmentBindingTests GmatQt)
   add_executable(GmatMatrixLiteralAssignmentTests tests/MatrixLiteralAssignmentTests.cpp)
   target_link_libraries(GmatMatrixLiteralAssignmentTests PRIVATE GmatQtFrontend)
   add_test(NAME QtAcceptance.MatrixLiteralAssignment COMMAND "$<TARGET_FILE:GmatMatrixLiteralAssignmentTests>")
   set_tests_properties(QtAcceptance.MatrixLiteralAssignment PROPERTIES LABELS "qt-acceptance-support;gmat-core" TIMEOUT 60 RESOURCE_LOCK gmat_qt_engine)

   add_executable(GmatQtNasaFunctionConicParameterBindingTests tests/NasaFunctionConicParameterBindingTests.cpp)
   target_link_libraries(GmatQtNasaFunctionConicParameterBindingTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionConicParameterBindingTests GmatQt)

   add_executable(GmatQtNasaFunctionTimeParameterBindingTests tests/NasaFunctionTimeParameterBindingTests.cpp)
   target_link_libraries(GmatQtNasaFunctionTimeParameterBindingTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionTimeParameterBindingTests GmatQt)
   add_executable(GmatQtNasaFunctionCartesianFrameBindingTests tests/NasaFunctionCartesianFrameBindingTests.cpp)
   target_link_libraries(GmatQtNasaFunctionCartesianFrameBindingTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionCartesianFrameBindingTests GmatQt)
   add_executable(GmatQtNasaFunctionAttitudeParameterBindingTests tests/NasaFunctionAttitudeParameterBindingTests.cpp)
   target_link_libraries(GmatQtNasaFunctionAttitudeParameterBindingTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionAttitudeParameterBindingTests GmatQt)
   add_executable(GmatQtNasaFunctionDerivedThrusterBindingTests tests/NasaFunctionDerivedThrusterBindingTests.cpp)
   target_link_libraries(GmatQtNasaFunctionDerivedThrusterBindingTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionDerivedThrusterBindingTests GmatQt)
   add_executable(GmatQtNasaFunctionRotationParameterBindingTests tests/NasaFunctionRotationParameterBindingTests.cpp)
   target_link_libraries(GmatQtNasaFunctionRotationParameterBindingTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionRotationParameterBindingTests GmatQt)
   add_executable(GmatQtNasaFunctionPlateParameterBindingTests tests/NasaFunctionPlateParameterBindingTests.cpp)
   target_link_libraries(GmatQtNasaFunctionPlateParameterBindingTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionPlateParameterBindingTests GmatQt)
   add_executable(GmatQtNasaFunctionPowerParameterBindingTests tests/NasaFunctionPowerParameterBindingTests.cpp)
   target_link_libraries(GmatQtNasaFunctionPowerParameterBindingTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionPowerParameterBindingTests GmatQt)
   add_executable(GmatQtNasaFunctionThrustAngleParameterBindingTests tests/NasaFunctionThrustAngleParameterBindingTests.cpp)
   target_link_libraries(GmatQtNasaFunctionThrustAngleParameterBindingTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFunctionThrustAngleParameterBindingTests GmatQt)
   if(NOT DEFINED PLUGIN_THRUSTFILE OR PLUGIN_THRUSTFILE)
      add_executable(GmatQtThrustAngleParameterNativeTests tests/ThrustAngleParameterNativeTests.cpp)
      target_link_libraries(GmatQtThrustAngleParameterNativeTests PRIVATE GmatQtFrontend ThrustFile)
      target_include_directories(GmatQtThrustAngleParameterNativeTests PRIVATE "${PROJECT_SOURCE_DIR}/plugins/ThrustFilePlugin/src/base/parameter" "${PROJECT_SOURCE_DIR}/plugins/ThrustFilePlugin/src/base/datareader" "${PROJECT_SOURCE_DIR}/plugins/ThrustFilePlugin/src/base/include")
   endif()
   set(GMAT_FUNCTION_BODY_KERNEL "${PROJECT_SOURCE_DIR}/application/data/planetary_ephem/spk/ceres_1900_2100.bsp")
   file(SHA256 "${GMAT_FUNCTION_BODY_KERNEL}" GMAT_FUNCTION_BODY_KERNEL_SHA256)
   configure_file(tests/NasaFunctionBodyCases.json.in NasaFunctionBodyCases.json @ONLY)
   add_executable(GmatGetLastStateBindingTests tests/GetLastStateBindingTests.cpp)
   target_link_libraries(GmatGetLastStateBindingTests PRIVATE GmatQtFrontend)
   add_executable(GmatMathResourceCopyTests tests/MathResourceCopyTests.cpp)
   target_link_libraries(GmatMathResourceCopyTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatMathResourceCopyTests GmatQt)
   # Plugins are configured after this directory; PLUGIN_EKF defaults to ON.
   if(NOT DEFINED PLUGIN_EKF OR PLUGIN_EKF)
      add_executable(GmatFirstOrderGaussMarkovCopyTests tests/FirstOrderGaussMarkovCopyTests.cpp)
      target_include_directories(GmatFirstOrderGaussMarkovCopyTests PRIVATE $<TARGET_PROPERTY:EKF,INCLUDE_DIRECTORIES>)
      target_link_libraries(GmatFirstOrderGaussMarkovCopyTests PRIVATE GmatQtFrontend EKF)
      add_executable(GmatSncProcessNoiseStateTests tests/SncProcessNoiseStateTests.cpp)
      target_include_directories(GmatSncProcessNoiseStateTests PRIVATE $<TARGET_PROPERTY:EKF,INCLUDE_DIRECTORIES>)
      target_link_libraries(GmatSncProcessNoiseStateTests PRIVATE GmatQtFrontend EKF)
   endif()
   add_executable(GmatQtNasaBatchOutputEdgeTests tests/NasaBatchOutputEdgeTests.cpp)
   target_include_directories(GmatQtNasaBatchOutputEdgeTests PRIVATE $<TARGET_PROPERTY:GmatEstimation,INCLUDE_DIRECTORIES>)
   target_link_libraries(GmatQtNasaBatchOutputEdgeTests PRIVATE GmatQtFrontend Qt6::Test GmatEstimation)
   add_dependencies(GmatQtNasaBatchOutputEdgeTests GmatQt)
   add_executable(GmatQtNasaFilterStkTests tests/NasaFilterStkTests.cpp)
   target_link_libraries(GmatQtNasaFilterStkTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFilterStkTests GmatQt)
   add_executable(GmatQtNasaTerminalEphemerisTests tests/NasaTerminalEphemerisTests.cpp)
   target_link_libraries(GmatQtNasaTerminalEphemerisTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaTerminalEphemerisTests GmatQt YukonOptimizer)
   add_executable(GmatQtNasaInterruptedEphemerisTests tests/NasaInterruptedEphemerisTests.cpp)
   target_link_libraries(GmatQtNasaInterruptedEphemerisTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaInterruptedEphemerisTests GmatQt YukonOptimizer)
   add_executable(GmatQtNasaNestedEphemerisTests tests/NasaNestedEphemerisTests.cpp)
   target_link_libraries(GmatQtNasaNestedEphemerisTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaNestedEphemerisTests GmatQt YukonOptimizer)
   add_executable(GmatQtNasaSolverEphemerisTests tests/NasaSolverEphemerisTests.cpp)
   target_link_libraries(GmatQtNasaSolverEphemerisTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaSolverEphemerisTests GmatQt YukonOptimizer)
   add_executable(GmatQtNasaEphemerisSamplingTests tests/NasaEphemerisSamplingTests.cpp)
   target_link_libraries(GmatQtNasaEphemerisSamplingTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaEphemerisSamplingTests GmatQt)
   add_executable(GmatQtNasaOemTextFieldsTests tests/NasaOemTextFieldsTests.cpp)
   target_link_libraries(GmatQtNasaOemTextFieldsTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaOemTextFieldsTests GmatQt)
   add_executable(GmatQtNasaOemFrameStateTests tests/NasaOemFrameStateTests.cpp)
   target_link_libraries(GmatQtNasaOemFrameStateTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaOemFrameStateTests GmatQt)
   add_executable(GmatQtNasaOemOutputTimeTests tests/NasaOemOutputTimeTests.cpp)
   target_link_libraries(GmatQtNasaOemOutputTimeTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaOemOutputTimeTests GmatQt)
   # Keep the frozen policy test intact while accepting native Windows CRLF
   # in the supplementary runner. Every numerical assertion remains identical.
   file(READ "${CMAKE_CURRENT_SOURCE_DIR}/tests/InterpolationSufficiencyTests.cpp" oem_policy_source)
   string(REPLACE "checkOemHeader(text);"
      "checkOemHeader(QString(text).replace(\"\\r\\n\",\"\\n\"));"
      oem_policy_source "${oem_policy_source}")
   file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/OemPortablePolicyTests.cpp" "${oem_policy_source}")
   add_executable(GmatQtOemPortablePolicyTests "${CMAKE_CURRENT_BINARY_DIR}/OemPortablePolicyTests.cpp")
   target_include_directories(GmatQtOemPortablePolicyTests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/tests")
   target_link_libraries(GmatQtOemPortablePolicyTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtOemPortablePolicyTests GmatQt)
   add_executable(GmatQtOemHermiteTests tests/OemHermiteTests.cpp)
   target_link_libraries(GmatQtOemHermiteTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtOemHermiteTests GmatQt)
   add_executable(GmatQtNasaOemRecordSupportTests tests/NasaOemRecordSupportTests.cpp)
   target_link_libraries(GmatQtNasaOemRecordSupportTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaOemRecordSupportTests GmatQt)
   add_executable(GmatQtEphemerisTests tests/EphemerisTests.cpp)
   target_link_libraries(GmatQtEphemerisTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtDynamicDataTests tests/DynamicDataTests.cpp)
   target_link_libraries(GmatQtDynamicDataTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtCalculatedPointTests tests/CalculatedPointTests.cpp)
   target_link_libraries(GmatQtCalculatedPointTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtDataInterfaceTests tests/DataInterfaceTests.cpp)
   target_link_libraries(GmatQtDataInterfaceTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtEstimationTests tests/EstimationTests.cpp)
   target_link_libraries(GmatQtEstimationTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtParameterTests tests/ParameterTests.cpp)
   add_executable(GmatQtPathTests tests/PathTests.cpp)
   add_executable(GmatQtFileThrustCardinalityTests tests/FileThrustCardinalityTests.cpp)
   target_link_libraries(GmatQtFileThrustCardinalityTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtPythonPathTests tests/PythonPathTests.cpp)
   target_link_libraries(GmatQtPythonPathTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtPythonPathTests GmatQt)
   add_executable(GmatQtSolarSystemTests tests/SolarSystemTests.cpp)
   add_executable(GmatQtCelestialBodyTests tests/CelestialBodyTests.cpp)
   target_link_libraries(GmatQtCelestialBodyTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtResourceRoundTripTests tests/ResourceRoundTripTests.cpp)
   target_link_libraries(GmatQtResourceRoundTripTests PRIVATE GmatQtFrontend)
   target_link_libraries(GmatQtSolarSystemTests PRIVATE GmatQtFrontend)
   target_link_libraries(GmatQtPathTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtPathTests GmatQt)
   target_link_libraries(GmatQtParameterTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtParameterTests GmatQt)
   add_executable(GmatQtInspectionTests tests/InspectionTests.cpp)
   target_link_libraries(GmatQtInspectionTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtInspectionTests GmatQt)
   add_executable(GmatQtKalmanTests tests/KalmanTests.cpp)
   target_link_libraries(GmatQtKalmanTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtKalmanTests GmatQt)
   add_executable(GmatQtCovarianceTests tests/CovarianceTests.cpp)
   add_executable(GmatQtPropagationColorTests tests/PropagationColorTests.cpp)
   add_executable(GmatQtRuntimeColorTests tests/RuntimeColorTests.cpp)
   add_executable(GmatQtGmatCallSyntaxTests tests/GmatCallSyntaxTests.cpp)
   target_link_libraries(GmatQtGmatCallSyntaxTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtGmatCallSyntaxTests GmatQt)
   add_executable(GmatQtFunctionFileNamesTests tests/FunctionFileNamesTests.cpp)
   target_link_libraries(GmatQtFunctionFileNamesTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtFunctionFileNamesTests GmatQt)
   add_executable(GmatQtSolverToggleTests tests/SolverToggleTests.cpp)
   add_executable(GmatQtSolverCorrectionTests tests/SolverCorrectionTests.cpp)
   add_executable(GmatQtSolverModeTests tests/SolverModeTests.cpp)
   add_executable(GmatQtGlobalScopeTests tests/GlobalScopeTests.cpp)
   target_link_libraries(GmatQtGlobalScopeTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtGlobalScopeTests GmatQt)
   add_executable(GmatQtSolverOperandTests tests/SolverOperandTests.cpp)
   target_link_libraries(GmatQtSolverOperandTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtSolverOperandTests GmatQt)
   add_executable(GmatQtConstraintTests tests/ConstraintTests.cpp)
   target_link_libraries(GmatQtConstraintTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtConstraintTests GmatQt)
   target_link_libraries(GmatQtSolverModeTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtSolverModeTests GmatQt)
   target_link_libraries(GmatQtSolverCorrectionTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtSolverCorrectionTests GmatQt)
   target_link_libraries(GmatQtSolverToggleTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtSolverToggleTests GmatQt)
   add_executable(GmatQtPluginCreationTests tests/PluginCreationTests.cpp)
   target_link_libraries(GmatQtPluginCreationTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtPluginCreationTests GmatQt)
   add_executable(GmatQtPlotImageExportTests tests/PlotImageExportTests.cpp)
   target_link_libraries(GmatQtPlotImageExportTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtPlotImageExportTests GmatQt)
   add_executable(GmatQtXYExportTests tests/XYExportTests.cpp)
   target_link_libraries(GmatQtXYExportTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtXYExportTests GmatQt)
   add_executable(GmatQtXYAxisTests tests/XYAxisTests.cpp)
   target_link_libraries(GmatQtXYAxisTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtXYAxisTests GmatQt)
   add_executable(GmatQtMarkerRasterTests tests/MarkerRasterTests.cpp)
   target_link_libraries(GmatQtMarkerRasterTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtMarkerRasterTests GmatQt)
   add_executable(GmatQtPythonCallTests tests/PythonCallTests.cpp)
   target_link_libraries(GmatQtPythonCallTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtPythonCallTests GmatQt)
   add_executable(GmatQtTogglePlotTests tests/TogglePlotTests.cpp)
   target_link_libraries(GmatQtTogglePlotTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtTogglePlotTests GmatQt)
   add_executable(GmatQtInvalidPlotDataTests tests/InvalidPlotDataTests.cpp)
   target_link_libraries(GmatQtInvalidPlotDataTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtInvalidPlotDataTests GmatQt)
   add_executable(GmatQtEphemerisToggleTests tests/EphemerisToggleTests.cpp)
   target_link_libraries(GmatQtEphemerisToggleTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtEphemerisToggleTests GmatQt)
   add_executable(GmatQtPropagationCovarianceTests tests/PropagationCovarianceTests.cpp)
   target_link_libraries(GmatQtPropagationCovarianceTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtPropagationCovarianceTests GmatQt)
   target_link_libraries(GmatQtRuntimeColorTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtRuntimeColorTests GmatQt)
   target_link_libraries(GmatQtPropagationColorTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtPropagationColorTests GmatQt)
   target_link_libraries(GmatQtCovarianceTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtCovarianceTests GmatQt)
   add_executable(GmatQtComparisonTests tests/ComparisonTests.cpp)
   target_link_libraries(GmatQtComparisonTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtThrustFileTests tests/ThrustFileTests.cpp)
   target_link_libraries(GmatQtThrustFileTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtScriptDocumentTests tests/ScriptDocumentTests.cpp)
   target_link_libraries(GmatQtScriptDocumentTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtScriptDocumentTests GmatQt)
   add_executable(GmatQtFocusUndoTests tests/FocusUndoTests.cpp)
   target_link_libraries(GmatQtFocusUndoTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtFocusUndoTests GmatQt)
   add_executable(GmatQtScriptEditingTests tests/ScriptEditingTests.cpp)
   target_link_libraries(GmatQtScriptEditingTests PRIVATE GmatQtFrontend)
   add_executable(GmatQtNasaScriptEditorTests tests/NasaScriptEditorTests.cpp)
   target_link_libraries(GmatQtNasaScriptEditorTests PRIVATE GmatQtFrontend Qt6::Test)
   add_executable(GmatQtNasaPanelButtonsTests tests/NasaPanelButtonsTests.cpp)
   target_link_libraries(GmatQtNasaPanelButtonsTests PRIVATE GmatQtFrontend Qt6::Test)
   add_executable(GmatQtPolyhedronTests tests/PolyhedronTests.cpp)
   target_link_libraries(GmatQtPolyhedronTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtPolyhedronTests GmatQt)
   add_executable(GmatQtExternalForceTests tests/ExternalForceTests.cpp)
   target_link_libraries(GmatQtExternalForceTests PRIVATE GmatQtFrontend)
   add_dependencies(GmatQtExternalForceTests GmatQt)
   find_package(Python3 REQUIRED COMPONENTS Interpreter)
   add_test(NAME QtGui.IsolatedWaylandExit COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/IsolatedWaylandExitTests.py")
   set_tests_properties(QtGui.IsolatedWaylandExit PROPERTIES LABELS qt-gui TIMEOUT 10)
   set(qt_test_runner "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunTest.py")
   function(add_qt_test name target)
      add_test(NAME ${name} COMMAND "${Python3_EXECUTABLE}" "${qt_test_runner}"
         "$<TARGET_FILE_DIR:GmatQt>" "$<TARGET_FILE_DIR:Qt6::Core>"
         $<TARGET_FILE:${target}> ${ARGN})
      set_tests_properties(${name} PROPERTIES LABELS qt-gui TIMEOUT 60
         RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endfunction()
   set(qt_test_startup "$<TARGET_FILE_DIR:GmatQt>/gmat_startup_qt.txt")
   if(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND QT_XVFB_RUN)
      foreach(copy_body Sun Mercury Venus Earth Luna Mars Jupiter Saturn Uranus Neptune Pluto)
         add_test(NAME QtGui.DefaultBodyCopy${copy_body} COMMAND "${Python3_EXECUTABLE}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            "$<TARGET_FILE:GmatQtDefaultBodyCopyTests>" "${qt_test_startup}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/DefaultBodyCopyCases.json" ${copy_body})
         set_tests_properties(QtGui.DefaultBodyCopy${copy_body} PROPERTIES
            LABELS qt-gui TIMEOUT 120 RESOURCE_LOCK gmat_qt_engine)
      endforeach()
      foreach(user_body Asteroid Comet Moon Planet)
         add_test(NAME QtGui.UserBodyCloneRecovery${user_body} COMMAND "${Python3_EXECUTABLE}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            "$<TARGET_FILE:GmatQtUserBodyCloneRecoveryTests>" "${qt_test_startup}" ${user_body})
         set_tests_properties(QtGui.UserBodyCloneRecovery${user_body} PROPERTIES
            LABELS qt-gui TIMEOUT 120 RESOURCE_LOCK gmat_qt_engine)
      endforeach()
      set(clone_catalog_cases Propagator GmatFunction)
      if(GMAT_QT_EXTERNAL_PLUGINS MATCHES "libVF13adOptimizer")
         list(APPEND clone_catalog_cases VF13ad)
      endif()
      if(PLUGIN_MATLABINTERFACE AND Matlab_FOUND)
         list(APPEND clone_catalog_cases MatlabFunction)
      endif()
      foreach(clone_kind IN LISTS clone_catalog_cases)
         add_test(NAME QtGui.CloneCatalog${clone_kind} COMMAND "${Python3_EXECUTABLE}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            "$<TARGET_FILE:GmatQtCloneCatalogCompletionTests>" "${qt_test_startup}" ${clone_kind})
         set_tests_properties(QtGui.CloneCatalog${clone_kind} PROPERTIES
            LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      endforeach()
      if(PLUGIN_MATLABINTERFACE AND Matlab_FOUND)
         add_test(NAME QtGui.CloneCatalogMatlabNameCollision COMMAND "${Python3_EXECUTABLE}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            "$<TARGET_FILE:GmatQtCloneCatalogCompletionTests>" "${qt_test_startup}" MatlabFunction collision)
         set_tests_properties(QtGui.CloneCatalogMatlabNameCollision PROPERTIES
            LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      endif()
   endif()
   add_qt_test(QtAcceptance.EventRootPolicy GmatQtEventRootScalarPolicyTests)
   if(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND QT_XVFB_RUN)
      add_test(NAME QtGui.FunctionBracketBoundaries COMMAND "${Python3_EXECUTABLE}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         "$<TARGET_FILE:GmatQtFunctionBracketBoundaryTests>" "${qt_test_startup}")
   else()
      add_qt_test(QtGui.FunctionBracketBoundaries GmatQtFunctionBracketBoundaryTests "${qt_test_startup}")
   endif()
   set_tests_properties(QtGui.FunctionBracketBoundaries PROPERTIES
      LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
   set_tests_properties(QtAcceptance.EventRootPolicy PROPERTIES LABELS "qt-acceptance-support;native-math")
   foreach(implementation_case PovGeometry OemNumeric CostForm FunctionSolverStop FunctionSolverPauseResume FunctionSyntax ToolbarContrast)
      add_qt_test(QtGui.Implementation${implementation_case} GmatQtImplementationVerificationTests "${qt_test_startup}" ${implementation_case})
   endforeach()
   foreach(remaining_case TwoBody BulirschFloor AnomalyWrites WorksheetModes PropagatePolicy EventBrent SourcePolicy SpkOrigins EclipseBrent)
      add_qt_test(QtGui.Implementation${remaining_case} GmatQtRemainingImplementationVerificationTests "${qt_test_startup}" ${remaining_case})
   endforeach()
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      foreach(function_policy_case SaveMission MatlabGuard)
         add_test(NAME QtGui.FunctionCommandPolicy${function_policy_case}
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
               "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
               "$<TARGET_FILE:GmatQtFunctionCommandPolicyTests>" "${qt_test_startup}" ${function_policy_case})
         set_tests_properties(QtGui.FunctionCommandPolicy${function_policy_case} PROPERTIES
            LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
      add_test(NAME QtGui.FunctionGlobalStoreLifetime
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtFunctionGlobalStoreLifetimeTests>" "${qt_test_startup}")
      set_tests_properties(QtGui.FunctionGlobalStoreLifetime PROPERTIES
         LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endif()
   foreach(interpolation_case Lagrange Spk SpkBackground Policy Boundaries)
      add_qt_test(QtGui.InterpolationSufficiency${interpolation_case} GmatQtInterpolationSufficiencyTests "${qt_test_startup}" ${interpolation_case})
   endforeach()
   foreach(interpolation_format CCSDS-OEM STK-TimePosVel Code-500 SPK)
      add_qt_test(QtGui.InterpolationPolicyGui${interpolation_format} GmatQtInterpolationPolicyGuiTests "${qt_test_startup}" ${interpolation_format})
   endforeach()
   foreach(user_body_orbit_case Moon Asteroid Comet Planet NestedMoon)
      add_qt_test(QtGui.UserBodyOrbit${user_body_orbit_case} GmatQtUserBodyOrbitTests "${qt_test_startup}" ${user_body_orbit_case})
   endforeach()
   file(READ "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaConstraintScalarCases.json" constraint_scalar_json)
   string(JSON constraint_scalar_count LENGTH "${constraint_scalar_json}" cases)
   math(EXPR constraint_scalar_last "${constraint_scalar_count} - 1")
   foreach(constraint_scalar_index RANGE 0 ${constraint_scalar_last})
      string(JSON constraint_scalar_key GET "${constraint_scalar_json}" cases ${constraint_scalar_index} key)
      add_qt_test(QtGui.NasaConstraintScalar${constraint_scalar_key} GmatQtNasaConstraintScalarTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaConstraintScalarCases.json" ${constraint_scalar_key})
      add_qt_test(QtGui.NasaMinimizeScalar${constraint_scalar_key} GmatQtNasaMinimizeScalarTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaConstraintScalarCases.json" ${constraint_scalar_key})
   endforeach()
   add_qt_test(QtGui.NasaBurnVnbAliases GmatQtNasaBurnVnbAliasTests "${qt_test_startup}")
   foreach(ground_body_symbol_case Dense Sparse)
      add_qt_test(QtGui.NasaGroundTrackBodySymbols${ground_body_symbol_case} GmatQtNasaGroundTrackBodySymbolTests "${qt_test_startup}" ${ground_body_symbol_case})
   endforeach()
   foreach(summary_extended_case For If IfElse While Target VaryTarget Achieve Optimize VaryOptimize Minimize NonlinearConstraint Maneuver BeginFiniteBurn EndFiniteBurn Toggle Save Global)
      add_qt_test(QtGui.NasaCommandSummaryExtended${summary_extended_case} GmatQtNasaCommandSummaryExtendedTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/mission-command-names/${summary_extended_case}.json" ${summary_extended_case})
   endforeach()
   add_qt_test(QtGui.NasaCommandSummaryPlots GmatQtNasaPlotCommandSummaryTests "${qt_test_startup}")
   foreach(mission_load_case IfElse Target Achieve Optimize VaryOptimize Minimize NonlinearConstraint Maneuver BeginFiniteBurn EndFiniteBurn Toggle Save Global)
      add_qt_test(QtGui.NasaMissionCommandLoad${mission_load_case} GmatQtNasaMissionCommandLoadTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/mission-command-names/${mission_load_case}.json" ${mission_load_case})
   endforeach()
   foreach(command_panel_load_case For If While VaryTarget Propagate Report)
      add_qt_test(QtGui.NasaMissionCommandPanelLoad${command_panel_load_case} GmatQtNasaMissionCommandPanelLoadTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/mission-command-names/${command_panel_load_case}.json" ${command_panel_load_case})
   endforeach()
   foreach(plot_lifecycle_command ClearPlot PenUp PenDown MarkPoint)
      add_qt_test(QtGui.NasaPlotCommandLifecycle${plot_lifecycle_command} GmatQtNasaPlotCommandLifecycleTests "${qt_test_startup}" ${plot_lifecycle_command})
   endforeach()
   foreach(mission_name_command For If IfElse While Target VaryTarget Achieve Optimize VaryOptimize Minimize NonlinearConstraint Propagate Maneuver BeginFiniteBurn EndFiniteBurn Report Toggle Save Global)
      set(mission_name_target GmatQtNasaMissionCommandNameTests)
      if(mission_name_command MATCHES "^(Optimize|VaryOptimize|NonlinearConstraint)$")
         set(mission_name_target GmatQtNasaMissionCommandNameCanonicalTests)
      endif()
      add_qt_test(QtGui.NasaMissionCommandNames${mission_name_command} ${mission_name_target} "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/mission-command-names/${mission_name_command}.json" ${mission_name_command})
   endforeach()
   foreach(plot_name_command ClearPlot PenUp PenDown MarkPoint)
      add_qt_test(QtGui.NasaPlotCommandNames${plot_name_command} GmatQtNasaPlotCommandNameTests "${qt_test_startup}" ${plot_name_command})
   endforeach()
   foreach(pen_policy_command PenUp PenDown)
      foreach(pen_policy_mode Debug Plain)
         add_qt_test(QtGui.NasaPenScriptPolicy${pen_policy_command}${pen_policy_mode} GmatQtNasaPenScriptPolicyTests "${qt_test_startup}" ${pen_policy_command} ${pen_policy_mode})
      endforeach()
   endforeach()
   foreach(plot_no_resource_command ClearPlot MarkPoint)
      add_qt_test(QtGui.NasaMissionTreeMenuPlotNoResources${plot_no_resource_command} GmatQtNasaPlotNoResourcesTests "${qt_test_startup}" ${plot_no_resource_command})
   endforeach()
   foreach(plot_tree_command MarkPoint ClearPlot PenUp PenDown)
      add_qt_test(QtGui.NasaMissionTreeMenuPlotDelete${plot_tree_command} GmatQtNasaPlotReferenceDeletionTests "${qt_test_startup}" ${plot_tree_command})
      foreach(plot_tree_position LeafBefore Empty Many BranchAppend BlockBefore BlockAfter EndBefore EndAfter LeafAfter)
         add_qt_test(QtGui.NasaMissionTreeMenuPlot${plot_tree_command}${plot_tree_position} GmatQtNasaPlotTreePositionTests "${qt_test_startup}" ${plot_tree_command} ${plot_tree_position})
      endforeach()
   endforeach()
   add_qt_test(QtGui.NasaCommandAssignment GmatQtNasaCommandLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" Assignment)
   add_qt_test(QtGui.NasaCommandFor GmatQtNasaCommandLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" For)
   add_qt_test(QtGui.NasaCommandIf GmatQtNasaCommandLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" If)
   add_qt_test(QtGui.NasaCommandIfNoElse GmatQtNasaCommandLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" IfNoElse)
   add_qt_test(QtGui.NasaCommandWhile GmatQtNasaCommandLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" While)
   add_qt_test(QtGui.NasaCommandScriptEvent GmatQtNasaCommandLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" ScriptEvent)
   add_qt_test(QtGui.NasaCommandReport GmatQtNasaCommandLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" Report)
   add_qt_test(QtGui.NasaCommandWrite GmatQtNasaCommandLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" Write)
   add_qt_test(QtGui.NasaCommandToggle GmatQtNasaCommandLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" Toggle)
   add_qt_test(QtGui.NasaCommandStop GmatQtNasaCommandLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" Stop)
   add_qt_test(QtGui.NasaCommandSave GmatQtNasaCommandLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" Save)
   add_qt_test(QtGui.NasaCommandGlobal GmatQtNasaCommandLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" Global)
   add_qt_test(QtGui.NasaCommandCommandEcho GmatQtNasaCommandLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" CommandEcho)
   add_qt_test(QtGui.NasaCommandPenUp GmatQtNasaCommandLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" PenUp)
   add_qt_test(QtGui.NasaCommandPenDown GmatQtNasaCommandLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" PenDown)
   add_qt_test(QtGui.NasaCommandManeuver GmatQtNasaCommandLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" Maneuver)
   add_qt_test(QtGui.NasaCommandBeginFiniteBurn GmatQtNasaCommandLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" BeginFiniteBurn)
   add_qt_test(QtGui.NasaCommandEndFiniteBurn GmatQtNasaCommandLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" EndFiniteBurn)
   add_qt_test(QtGui.NasaCommandTarget GmatQtNasaCommandLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" Target)
   add_qt_test(QtGui.NasaCommandOptimize GmatQtNasaCommandLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" Optimize)
   add_qt_test(QtGui.NasaCommandClearPlot GmatQtNasaCommandLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" ClearPlot)
   add_qt_test(QtGui.NasaCommandMarkPoint GmatQtNasaCommandLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" MarkPoint)
   add_qt_test(QtGui.NasaCommandPropagate GmatQtNasaCommandLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" Propagate)
   add_qt_test(QtGui.NasaCommandVary GmatQtNasaCommandLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" Vary)
   add_qt_test(QtGui.NasaCommandAchieve GmatQtNasaCommandLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" Achieve)
   add_qt_test(QtGui.NasaCommandMinimize GmatQtNasaCommandLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" Minimize)
   add_qt_test(QtGui.NasaCommandNonlinearConstraint GmatQtNasaCommandLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" NonlinearConstraint)
   add_qt_test(QtGui.NasaCommandVaryOptimize GmatQtNasaCommandLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" VaryOptimize)
   add_qt_test(QtGui.NasaCommandRunSimulator GmatQtNasaCommandLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" RunSimulator)
   add_qt_test(QtGui.NasaCommandRunEstimator GmatQtNasaCommandLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" RunEstimator)
   add_qt_test(QtGui.NasaBallistics GmatQtNasaBallisticsTests "${qt_test_startup}")
   add_qt_test(QtGui.NasaBallisticSrp GmatQtNasaBallisticSrpTests "${qt_test_startup}")
   add_qt_test(QtGui.NasaCannonballDrag GmatQtNasaCannonballDragTests "${qt_test_startup}")
   foreach(function_resource_case IN ITEMS ChemicalTank ChemicalThruster Transmitter Transponder GroundStation ImpulsiveBurn DifferentialCorrector BatchEstimator ExtendedKalmanFilter Simulator Yukon)
      add_qt_test(QtGui.NasaFunctionResource${function_resource_case} GmatQtNasaFunctionResourceTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionResourceCases.json" ${function_resource_case})
   endforeach()
   foreach(function_reference_case IN ITEMS Receiver Antenna Formation FiniteBurn Barycenter LibrationPoint)
      add_qt_test(QtGui.NasaFunctionReference${function_reference_case} GmatQtNasaFunctionReferenceTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionReferenceCases.json" ${function_reference_case})
   endforeach()
   foreach(function_extended_resource_case IN ITEMS ElectricTank ElectricThruster SolarPowerSystem NuclearPowerSystem ConicalFOV RectangularFOV ErrorModel ProcessNoiseModel EstimatedParameter OrbitView ReportFile)
      add_qt_test(QtGui.NasaFunctionResourceExtended${function_extended_resource_case} GmatQtNasaFunctionResourceTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionExtendedResourceCases.json" ${function_extended_resource_case})
   endforeach()
   add_qt_test(QtGui.NasaCreatableResourceCatalog GmatQtNasaCreatableResourceCatalogTests "${qt_test_startup}")
   foreach(function_builtin_case IN ITEMS QuaternionProduct QuaternionRotation QuaternionDCM Sign SignAlias StringNumber StringNumberAlias NumberString NumberStringAlias TimeConversion SystemClock RandomSeed TimedPause TimedPauseAlias FixedRotation QuaternionProductZero QuaternionRotationZero QuaternionDCMZero StringNumberInvalid)
      add_qt_test(QtGui.NasaFunctionBuiltin${function_builtin_case} GmatQtNasaFunctionBuiltinTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionBuiltinCases.json" ${function_builtin_case})
   endforeach()
   foreach(external_plugin_case IN ITEMS Enabled Absent Missing)
      add_qt_test(QtGui.NasaExternalPlugin${external_plugin_case} Python3::Interpreter
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunExternalPluginTest.py" "${qt_test_startup}"
         "$<TARGET_FILE:GmatQtExternalAcceptancePlugin>" "$<TARGET_FILE:GmatQtNasaExternalPluginTests>" ${external_plugin_case})
   endforeach()
   foreach(function_file_policy_case IN ITEMS Utf8Literal PrefixRecovery TrailingSuffix InvalidUtf8Comment)
      add_qt_test(QtGui.NasaFunctionFilePolicy${function_file_policy_case} GmatQtNasaFunctionFilePolicyTests "${qt_test_startup}" ${function_file_policy_case})
   endforeach()
   add_qt_test(QtAcceptance.ResourcePolymorphicCopy GmatQtNasaResourceCopyTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionExtendedResourceCases.json")
   set_tests_properties(QtAcceptance.ResourcePolymorphicCopy PROPERTIES LABELS "qt-gui;qt-acceptance-transaction")
   add_qt_test(QtGui.NasaHarmonicGravityEarth GmatQtNasaHarmonicGravityTests "${qt_test_startup}" Earth "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/HarmonicGravityOracle.py")
   add_qt_test(QtGui.NasaHarmonicGravityCeres GmatQtNasaHarmonicGravityTests "${qt_test_startup}" Ceres "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/HarmonicGravityOracle.py")
   set_tests_properties(QtGui.NasaHarmonicGravityEarth QtGui.NasaHarmonicGravityCeres PROPERTIES TIMEOUT 180)
   add_qt_test(QtGui.NasaLifecycleSpacecraft GmatQtNasaResourceLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceCases.json" Spacecraft)
   add_qt_test(QtGui.NasaLifecycleChemicalTank GmatQtNasaResourceLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceCases.json" ChemicalTank)
   add_qt_test(QtGui.NasaLifecycleChemicalThruster GmatQtNasaResourceLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceCases.json" ChemicalThruster)
   add_qt_test(QtGui.NasaLifecycleTransmitter GmatQtNasaResourceLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceCases.json" Transmitter)
   add_qt_test(QtGui.NasaLifecycleTransponder GmatQtNasaResourceLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceCases.json" Transponder)
   add_qt_test(QtGui.NasaLifecycleReceiver GmatQtNasaResourceLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceCases.json" Receiver)
   add_qt_test(QtGui.NasaLifecycleAntenna GmatQtNasaResourceLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceCases.json" Antenna)
   add_qt_test(QtGui.NasaLifecycleGroundStation GmatQtNasaResourceLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceCases.json" GroundStation)
   add_qt_test(QtGui.NasaLifecycleFormation GmatQtNasaResourceLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceCases.json" Formation)
   add_qt_test(QtGui.NasaLifecycleImpulsiveBurn GmatQtNasaResourceLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceCases.json" ImpulsiveBurn)
   add_qt_test(QtGui.NasaLifecycleFiniteBurn GmatQtNasaResourceLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceCases.json" FiniteBurn)
   add_qt_test(QtGui.NasaLifecycleBarycenter GmatQtNasaResourceLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceCases.json" Barycenter)
   add_qt_test(QtGui.NasaLifecycleLibrationPoint GmatQtNasaResourceLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceCases.json" LibrationPoint)
   add_qt_test(QtGui.NasaLifecyclePropagator GmatQtNasaResourceLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceCases.json" Propagator)
   add_qt_test(QtGui.NasaLifecycleForceModel GmatQtNasaResourceLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaForceModelCases.json" ForceModel)
   add_qt_test(QtGui.NasaLifecycleDifferentialCorrector GmatQtNasaResourceLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceCases.json" DifferentialCorrector)
   add_qt_test(QtGui.NasaLifecycleBatchEstimator GmatQtNasaResourceLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceCases.json" BatchEstimator)
   add_qt_test(QtGui.NasaLifecycleExtendedKalmanFilter GmatQtNasaResourceLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceCases.json" ExtendedKalmanFilter)
   add_qt_test(QtGui.NasaLifecycleSimulator GmatQtNasaResourceLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceCases.json" Simulator)
   add_qt_test(QtGui.NasaLifecycleXYPlot GmatQtNasaResourceLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceCases.json" XYPlot)
   add_qt_test(QtGui.NasaLifecycleOrbitView GmatQtNasaResourceLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceCases.json" OrbitView)
   add_qt_test(QtGui.NasaLifecycleReportFile GmatQtNasaResourceLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceCases.json" ReportFile)
   add_qt_test(QtGui.NasaLifecycleEphemerisFile GmatQtNasaResourceLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceCases.json" EphemerisFile)
   add_qt_test(QtGui.NasaLifecycleVariable GmatQtNasaResourceLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceCases.json" Variable)
   add_qt_test(QtGui.NasaLifecycleString GmatQtNasaResourceLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceCases.json" String)
   add_qt_test(QtGui.NasaLifecycleCoordinateSystem GmatQtNasaResourceLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceCases.json" CoordinateSystem)
   add_qt_test(QtGui.NasaLifecycleYukon GmatQtNasaResourceLifecycleTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceCases.json" Yukon)
   # Plugin targets are declared after this directory; use the same supported
   # configuration inputs as the MATLAB/Fmincon acceptance block below.
   if(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND PLUGIN_FMINCONOPTIMIZER AND PLUGIN_MATLABINTERFACE AND Matlab_FOUND)
      add_qt_test(QtGui.ResourceInventoryFminconLifecycle GmatQtNasaResourceLifecycleTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/ResourceInventorySupplementaryCases.json" Fmincon)
      add_dependencies(GmatQtNasaResourceLifecycleTests FminconOptimizer)
   endif()
   add_qt_test(QtGui.SharedPlayback GmatQtSharedPlaybackTests "${qt_test_startup}")
   set_property(TEST QtGui.SharedPlayback APPEND PROPERTY LABELS qt-acceptance-offscreen)
   add_qt_test(QtGui.SharedPlaybackButtons GmatQtSharedPlaybackTests "${qt_test_startup}" --buttons)
   add_qt_test(QtGui.SharedPlaybackAccessibility GmatQtSharedPlaybackAccessibilityTests "${qt_test_startup}")
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      add_test(NAME QtAcceptance.AttitudeUnits COMMAND "${Python3_EXECUTABLE}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
         "$<TARGET_FILE:GmatQtAttitudeUnitTests>" "${qt_test_startup}")
      set_tests_properties(QtAcceptance.AttitudeUnits PROPERTIES
         LABELS "qt-gui;qt-acceptance-support" TIMEOUT 60 RESOURCE_LOCK gmat_qt_engine
         WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      add_test(NAME QtAcceptance.SpacecraftDimensionlessUnits COMMAND "${Python3_EXECUTABLE}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
         "$<TARGET_FILE:GmatQtAttitudeUnitTests>" "${qt_test_startup}" --ballistics)
      set_tests_properties(QtAcceptance.SpacecraftDimensionlessUnits PROPERTIES
         LABELS "qt-gui;qt-acceptance-support" TIMEOUT 60 RESOURCE_LOCK gmat_qt_engine
         WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endif()
   add_qt_test(QtGui.InterpolatedPlayback GmatQtInterpolatedPlaybackTests)
   add_qt_test(QtGui.SkyControls GmatQtSkyControlsTests "${qt_test_startup}")
   add_qt_test(QtGui.ResourceCreationDefaults GmatQtResourceCreationDefaultsTests "${qt_test_startup}")
   add_qt_test(QtGui.OrbitViewCreationDefaults GmatQtOrbitViewCreationDefaultsTests "${qt_test_startup}")
   add_qt_test(QtGui.UnifiedResources GmatQtUnifiedResourceTests "${qt_test_startup}")
   add_qt_test(QtGui.CoordinateCreation GmatQtCoordinateCreationTests "${qt_test_startup}")
   add_qt_test(QtGui.ChemicalTankApply GmatQtChemicalTankApplyTests "${qt_test_startup}")
   add_qt_test(QtTutorials.OrbitRoundTrip GmatQtTutorialOrbitRoundTripTests "${qt_test_startup}")
   add_qt_test(QtTutorials.ForceOrder GmatQtTutorialForceOrderTests "${qt_test_startup}")
   # These exercise frontend transactions, not the authored tutorial widgets.
   set_property(TEST QtTutorials.OrbitRoundTrip QtTutorials.ForceOrder
      APPEND PROPERTY LABELS "qt-acceptance-transaction")
   add_qt_test(QtGui.PropSetupApply GmatQtPropSetupApplyTests "${qt_test_startup}")
   add_qt_test(QtGui.NasaErrorControl GmatQtNasaErrorControlTests "${qt_test_startup}")
   set_property(TEST QtGui.NasaErrorControl APPEND PROPERTY ENVIRONMENT "GMAT_QT_ACCEPTANCE_TERMINAL_ONLY=0")
   add_qt_test(QtGui.NasaTerminalSteps GmatQtNasaErrorControlTests "${qt_test_startup}")
   set_property(TEST QtGui.NasaTerminalSteps APPEND PROPERTY ENVIRONMENT "GMAT_QT_ACCEPTANCE_TERMINAL_ONLY=1")
   add_qt_test(QtGui.NasaForceModelWindow GmatQtNasaForceModelWindowTests "${qt_test_startup}")
   add_qt_test(QtGui.NasaForceModelTransactions GmatQtNasaForceModelTransactionsTests "${qt_test_startup}")
   add_qt_test(QtGui.NasaForceModelClone GmatQtNasaForceModelCloneTests "${qt_test_startup}")
   add_qt_test(QtGui.PublicationEpochContract GmatQtNasaPublicationEpochTests "${qt_test_startup}")
   add_qt_test(QtGui.SpkCanonicalEpochContract GmatQtNasaSpkCanonicalEpochTests "${qt_test_startup}")
   add_qt_test(QtGui.SharedSampleContract GmatQtNasaSharedSampleTests "${qt_test_startup}")
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      file(READ "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaInertialDefinitionCases.json" inertial_definition_json)
      string(JSON inertial_definition_count LENGTH "${inertial_definition_json}" cases)
      math(EXPR inertial_definition_last "${inertial_definition_count} - 1")
      foreach(inertial_definition_index RANGE 0 ${inertial_definition_last})
         string(JSON inertial_definition_key GET "${inertial_definition_json}" cases ${inertial_definition_index} key)
         add_test(NAME QtGui.NativeNasaInertialDefinition${inertial_definition_key} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaInertialDefinitionTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaInertialDefinitionCases.json" ${inertial_definition_key})
         set_tests_properties(QtGui.NativeNasaInertialDefinition${inertial_definition_key} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      endforeach()
      file(READ "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFrameStateDefinitionCases.json" frame_state_json)
      string(JSON frame_state_count LENGTH "${frame_state_json}" cases)
      math(EXPR frame_state_last "${frame_state_count} - 1")
      foreach(frame_state_index RANGE 0 ${frame_state_last})
         string(JSON frame_state_key GET "${frame_state_json}" cases ${frame_state_index} key)
         add_test(NAME QtGui.NativeNasaFrameState${frame_state_key} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaFrameStateDefinitionTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFrameStateDefinitionCases.json" ${frame_state_key})
         set_tests_properties(QtGui.NativeNasaFrameState${frame_state_key} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      endforeach()
      foreach(central_body_case Sun Mercury Venus Mars Jupiter Saturn Uranus Neptune Pluto UserMoon UserComet UserPlanet)
         add_test(NAME QtGui.NativeNasaCentralBodyPropagation${central_body_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaCentralBodyPropagationTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCentralBodyPropagationCases.json" ${central_body_case})
         set_tests_properties(QtGui.NativeNasaCentralBodyPropagation${central_body_case} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      endforeach()
      foreach(named_frame_case MJ2000Eq MOEEq MOEEc TOEEq TOEEc BodyInertialCustom BodyInertialMars MODEq MODEc TODEq TODEc GSE GSM Topocentric BodyFixed Barycenter Libration BodyInertialEarth)
         foreach(frame_consumer Thruster Impulse)
            add_test(NAME QtGui.NativeNasaNamedFrame${named_frame_case}${frame_consumer} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
               "${CMAKE_COMMAND}" -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
               $<TARGET_FILE:GmatQtNasaNamedFrameConsumerTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaNamedFrameConsumerCases.json" ${named_frame_case} ${frame_consumer})
            set_tests_properties(QtGui.NativeNasaNamedFrame${named_frame_case}${frame_consumer} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
         endforeach()
      endforeach()
   endif()
   foreach(fixed_frame_case Inertial Ecliptic Translated BodySpin BodySweep OrbitRadial OrbitVelocity)
      add_test(NAME QtGui.NativeNasaAttitudeFixedFrame${fixed_frame_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtNasaAttitudeFixedFrameTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/AttitudeFixedFrameCases.json" ${fixed_frame_case})
      set_tests_properties(QtGui.NativeNasaAttitudeFixedFrame${fixed_frame_case} PROPERTIES LABELS qt-gui TIMEOUT 300)
   endforeach()
   file(READ "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaAttitudeDeclaredFrameCases.json" attitude_declared_json)
   string(JSON attitude_declared_count LENGTH "${attitude_declared_json}" cases)
   math(EXPR attitude_declared_last "${attitude_declared_count} - 1")
   foreach(attitude_declared_index RANGE 0 ${attitude_declared_last})
      string(JSON attitude_declared_key GET "${attitude_declared_json}" cases ${attitude_declared_index} key)
      add_test(NAME QtGui.NativeNasaAttitudeDeclaredFrame${attitude_declared_key}
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtNasaAttitudeDeclaredFrameTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaAttitudeDeclaredFrameCases.json" ${attitude_declared_key})
      set_tests_properties(QtGui.NativeNasaAttitudeDeclaredFrame${attitude_declared_key} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
   endforeach()
   add_qt_test(QtGui.OriginRelativeStateContract GmatQtNasaOriginRelativeStateTests "${qt_test_startup}")
   add_qt_test(QtGui.ObjectAccelerationDerivativeContract GmatQtNasaObjectAccelerationDerivativeTests "${qt_test_startup}")
   add_qt_test(QtAcceptance.ICRFLoaderLifecycle GmatQtIcrfLoaderLifecycleTests "${qt_test_startup}")
   add_qt_test(QtAcceptance.GroundTrackGeodeticPrecision GmatQtGroundTrackGeodeticTests)
   add_qt_test(QtAcceptance.DeFileDomain GmatQtDeFileDomainTests
      "${CMAKE_SOURCE_DIR}/application/data/planetary_ephem/de/leDE1941.405")
   set_tests_properties(QtAcceptance.DeFileDomain PROPERTIES
      LABELS "qt-gui;qt-acceptance-support;gmat-core" TIMEOUT 60)
   add_qt_test(QtAcceptance.DeFileDeltaBoundaries GmatQtDeFileDeltaBoundaryTests
      "${CMAKE_SOURCE_DIR}/application/data/planetary_ephem/de/leDE1941.405")
   set_tests_properties(QtAcceptance.DeFileDeltaBoundaries PROPERTIES
      LABELS "qt-gui;qt-acceptance-support;gmat-core" TIMEOUT 60)
   set_tests_properties(QtAcceptance.GroundTrackGeodeticPrecision PROPERTIES
      LABELS "qt-gui;qt-acceptance-support;gmat-core" TIMEOUT 60)
   set_tests_properties(QtAcceptance.ICRFLoaderLifecycle PROPERTIES LABELS "qt-gui;qt-acceptance-support;gmat-core" TIMEOUT 60)
   foreach(spk_boundary_case Storage Recovery)
      add_qt_test(QtGui.SpkWriterBoundary${spk_boundary_case} GmatQtNasaSpkWriterBoundaryTests "${qt_test_startup}" ${spk_boundary_case})
   endforeach()
   add_qt_test(QtGui.NasaGravityValidation GmatQtNasaGravityValidationTests "${qt_test_startup}")
   add_qt_test(QtGui.NasaGravityDialog GmatQtNasaGravityDialogTests "${qt_test_startup}" controls)
   add_qt_test(QtGui.NasaTideEarthInherited GmatQtNasaGravityDialogTests "${qt_test_startup}" runtime-earth-inherited)
   add_qt_test(QtGui.NasaTideEarthFile GmatQtNasaGravityDialogTests "${qt_test_startup}" runtime-earth-file)
   add_qt_test(QtGui.NasaTideEarthPole GmatQtNasaGravityDialogTests "${qt_test_startup}" runtime-earth-pole)
   add_qt_test(QtGui.NasaTideLunarFile GmatQtNasaGravityDialogTests "${qt_test_startup}" runtime-lunar-file)
   add_qt_test(QtGui.NasaUserGravity GmatQtNasaUserGravityTests "${qt_test_startup}")
   add_qt_test(QtGui.NasaStateTransitionForward GmatQtNasaStateTransitionTests "${qt_test_startup}" forward)
   add_qt_test(QtGui.NasaStateTransitionBackward GmatQtNasaStateTransitionTests "${qt_test_startup}" backward)
   foreach(station_case IN ITEMS SphericalSphere SphericalEllipsoid CartesianSphere CartesianEllipsoid
      NorthSphere NorthEllipsoid SouthSphere SouthEllipsoid EquatorSphere EquatorEllipsoid)
      add_qt_test(QtGui.NasaStation${station_case} GmatQtNasaStationCoordinateTests "${qt_test_startup}" ${station_case})
   endforeach()
   foreach(point IN ITEMS L1 L2 L3 L4 L5)
      foreach(point_family IN ITEMS Celestial BaryPrimary BarySecondary)
         add_qt_test(QtGui.NasaCalculated${point}${point_family} GmatQtNasaCalculatedStateTests "${qt_test_startup}" ${point}${point_family})
      endforeach()
   endforeach()
   add_qt_test(QtGui.NasaCalculatedL1Defaults GmatQtNasaCalculatedStateTests "${qt_test_startup}" L1Defaults)
   foreach(center_case IN ITEMS BarycenterMixture BarycenterUserOnly BarycenterDefault)
      add_qt_test(QtGui.NasaCalculated${center_case} GmatQtNasaCalculatedStateTests "${qt_test_startup}" ${center_case})
   endforeach()
   foreach(dc_method IN ITEMS Forward Central Backward)
      foreach(dc_case IN ITEMS Verbose Quiet Limit1 Limit2 Converged1)
         add_qt_test(QtGui.NasaDifferential${dc_method}${dc_case} GmatQtNasaDifferentialTests "${qt_test_startup}" ${dc_method}${dc_case})
      endforeach()
   endforeach()
   foreach(dc_style IN ITEMS Normal Concise Debug)
      add_qt_test(QtGui.NasaDifferentialForward${dc_style} GmatQtNasaDifferentialTests "${qt_test_startup}" Forward${dc_style})
   endforeach()
   add_qt_test(QtGui.UnicodeFileNames GmatQtUnicodeFileNameTests)
   foreach(spk_case IN ITEMS EpochControls Type9Forward Type9Backward Type13Forward Type13Backward EphemStart ExplicitNumeric ExplicitGregorian)
      add_qt_test(QtGui.NasaSpk${spk_case} GmatQtNasaSpkTests "${qt_test_startup}" ${spk_case})
   endforeach()
   add_qt_test(QtGui.SpkEpochInputOracle GmatQtSpkEpochOracle "${CMAKE_SOURCE_DIR}/application/data/time/SPICELeapSecondKernel.tls" "${CMAKE_CURRENT_SOURCE_DIR}/tests/SpkEpochCases.json" --verify)
   add_qt_test(QtGui.LeapSecondInputs GmatQtLeapSecondInputTests "${CMAKE_SOURCE_DIR}/application/data/time/tai-utc.dat" "${CMAKE_SOURCE_DIR}/application/data/time/SPICELeapSecondKernel.tls")
   foreach(leap_state_case ResetFlag ImplicitFlag UniformNoTable IdentityFlag)
      add_qt_test(QtAcceptance.LeapSecond${leap_state_case} GmatQtLeapSecondStateTests "${CMAKE_SOURCE_DIR}/application/data/time/tai-utc.dat" "${CMAKE_SOURCE_DIR}/application/data/time/SPICELeapSecondKernel.tls" ${leap_state_case})
      set_tests_properties(QtAcceptance.LeapSecond${leap_state_case} PROPERTIES LABELS "qt-acceptance-support")
   endforeach()
   foreach(spk_epoch_scenario IN ITEMS J2000 PreLeap LeapSecond PostLeap)
      add_qt_test(QtGui.NasaSpkEpochExecution${spk_epoch_scenario} GmatQtNasaSpkEpochExecutionTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/SpkEpochCases.json" ${spk_epoch_scenario})
   endforeach()
   foreach(spk_draft_case IN ITEMS Create Edit Families)
      add_qt_test(QtGui.NasaSpkDraft${spk_draft_case} GmatQtNasaSpkDraftTests "${qt_test_startup}" ${spk_draft_case})
   endforeach()
   foreach(spk_kernel_case IN ITEMS Swap Priority Invalid PickerCancel)
      add_qt_test(QtGui.NasaSpkKernel${spk_kernel_case} GmatQtNasaSpkKernelTests "${qt_test_startup}" ${spk_kernel_case})
   endforeach()
   foreach(spk_group_case IN ITEMS SyncNumForward SyncNumBackward SyncEphemForward SyncEphemBackward
      IndependentNumForward IndependentNumBackward IndependentEphemForward IndependentEphemBackward
      RepeatedSpk BoundarySTM BoundaryAMatrix BoundaryCovariance BoundaryObjects SyncTwoNumeric IndependentTwoNumeric)
      add_qt_test(QtGui.NasaSpkGroups${spk_group_case} GmatQtNasaSpkGroupsTests "${qt_test_startup}" ${spk_group_case})
   endforeach()
   add_qt_test(QtGui.NasaSpkModifierOrder GmatQtNasaPropagationModifierTests "${qt_test_startup}")
   foreach(orbit_definition_case Cartesian Keplerian ModifiedKeplerian Equinoctial SphericalAZFPA SphericalRADEC)
      add_qt_test(QtGui.NasaOrbitDefinition${orbit_definition_case} GmatQtNasaOrbitDefinitionTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaOrbitDefinitionCases.json" ${orbit_definition_case})
   endforeach()
   foreach(orbit_extra_definition_case ModifiedEquinoctial AlternateEquinoctial Delaunay IncomingAsymptote OutgoingAsymptote)
      add_qt_test(QtGui.NasaOrbitDefinition${orbit_extra_definition_case} GmatQtNasaOrbitDefinitionTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaOrbitExtraDefinitionCases.json" ${orbit_extra_definition_case})
   endforeach()
   foreach(planetodetic_case Sphere Earthlike Oblate Southern)
      add_qt_test(QtGui.NasaPlanetodetic${planetodetic_case} GmatQtNasaPlanetodeticTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaPlanetodeticCases.json" ${planetodetic_case})
   endforeach()
   foreach(brouwer_origin_case BrouwerMeanShort BrouwerMeanLong)
      add_qt_test(QtGui.NasaBrouwerOrigin${brouwer_origin_case} GmatQtNasaBrouwerOriginTests "${qt_test_startup}" ${brouwer_origin_case})
   endforeach()
   foreach(brouwer_definition_case BrouwerMeanShort BrouwerMeanLong)
      add_qt_test(QtGui.NasaOrbitDefinition${brouwer_definition_case} GmatQtNasaOrbitDefinitionTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaBrouwerDefinitionCases.json" ${brouwer_definition_case})
   endforeach()
   foreach(critical_case Inclination63p2 Inclination64p0)
      add_test(NAME QtGui.NasaBrouwerCritical${critical_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaBrouwerCriticalRotationTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaBrouwerCriticalRotationCases.json" ${critical_case})
      set_tests_properties(QtGui.NasaBrouwerCritical${critical_case} PROPERTIES LABELS qt-gui TIMEOUT 120 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   add_qt_test(QtGui.BrouwerSourceParity GmatQtNasaBrouwerSourceParityTests "${CMAKE_CURRENT_SOURCE_DIR}/tests/BrouwerSourceParityCases.json")
   add_qt_test(QtAcceptance.BrouwerSourceParityCurrent GmatQtNasaBrouwerSourceParityTests
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/BrouwerCurrentSourceParityCases.json")
   set_tests_properties(QtAcceptance.BrouwerSourceParityCurrent PROPERTIES
      LABELS "native-math;qt-acceptance-support" TIMEOUT 120)
   foreach(brouwer_frame_kind Short Long)
      add_qt_test(QtAcceptance.Brouwer${brouwer_frame_kind}FrameDefinition GmatQtBrouwerFrameDefinitionTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/BrouwerFrameDefinitionCases.json" BrouwerMean${brouwer_frame_kind})
      add_qt_test(QtAcceptance.Brouwer${brouwer_frame_kind}PlaneInvariant GmatQtHyperbolicAnomalyWriteTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/BrouwerPlaneInvariantCases.json" BrouwerMean${brouwer_frame_kind}PlaneInvariant)
      foreach(brouwer_frame_case Read WriteSMA WriteECC WriteINC WriteRAAN WriteAOP WriteMA)
         add_qt_test(QtAcceptance.Brouwer${brouwer_frame_kind}Ecliptic${brouwer_frame_case} GmatQtHyperbolicAnomalyWriteTests
            "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/BrouwerFrameParameterCases.json" Brouwer${brouwer_frame_kind}Ecliptic${brouwer_frame_case})
      endforeach()
   endforeach()
   # The original strict-field trial remains a diagnostic executable: the
   # retained mean model has multiple roots near critical inclination.
   # Acceptance checks every returned root by independent physical reconstruction.
   add_qt_test(QtAcceptance.BrouwerTransportEquivalence Python3::Interpreter
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunBrouwerTransportAcceptance.py"
      "$<TARGET_FILE:GmatQtBrouwerTransportObservationTests>" "${qt_test_startup}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/BrouwerTransportCases.json" "${CMAKE_SOURCE_DIR}")
   add_qt_test(QtAcceptance.BrouwerFrameContract GmatQtBrouwerFrameContractTests
      "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/BrouwerFrameParameterCases.json")
   foreach(solver_backend_case FileThrustTarget FileThrustOptimize FindEventsTarget FindEventsOptimize)
      add_qt_test(QtAcceptance.SolverBackend${solver_backend_case} GmatQtSolverBackendCommandTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/SolverBackendCommandCases.json" ${solver_backend_case})
   endforeach()
   add_qt_test(QtAcceptance.SharedSubscriberScalarBinding GmatQtSharedSubscriberScalarBindingTests)
   foreach(solver_ck_case Target Optimize)
      add_qt_test(QtAcceptance.SolverCkOutput${solver_ck_case} GmatQtSolverCkOutputTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/SolverCkOutputCases.json" ${solver_ck_case})
   endforeach()
   foreach(estimator_ck_family Batch Filter Smoother)
      add_qt_test(QtAcceptance.EstimatorCk${estimator_ck_family} Python3::Interpreter
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunEstimatorCkAcceptance.py"
         "$<TARGET_FILE:GmatQtEstimatorCkObservationTests>" "${qt_test_startup}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/estimator-ck/${estimator_ck_family}.json" ${estimator_ck_family})
   endforeach()
   foreach(function_matrix_family ClearPlot PenUp PenDown MarkPoint CommandEcho NestedEvent UpdateDynamicData Set Save While Optimize Stop CallPythonFunction NoOp)
      add_qt_test(QtAcceptance.FunctionMatrix${function_matrix_family} GmatQtFunctionCommandMatrixTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/function-command-matrix/${function_matrix_family}.json" ${function_matrix_family})
   endforeach()
   foreach(matrix_family BeginFiniteBurn Maneuver Toggle Save Global ClearPlot PenUp PenDown MarkPoint Write CommandEcho CallBuiltinGmatFunction CallGmatFunction CallPythonFunction UpdateDynamicData NestedEvent Set Navigation NoOp)
      foreach(matrix_context Target Optimize)
         add_qt_test(QtAcceptance.CommandMatrix${matrix_family}${matrix_context} GmatQtEnclosingSolverCommandTests
            "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/enclosing-solver-commands/${matrix_family}${matrix_context}.json" ${matrix_family})
      endforeach()
   endforeach()
   foreach(initial_guess_context Target Optimize)
      add_qt_test(QtAcceptance.InitialGuessPlots${initial_guess_context} GmatQtInitialGuessPlotTests
         "${qt_test_startup}" ${initial_guess_context})
      add_qt_test(QtAcceptance.CommandMatrixSaveMissionImmediate${initial_guess_context} GmatQtEnclosingSolverCommandTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/enclosing-solver-commands/SaveMissionImmediate${initial_guess_context}.json" SaveMissionFollowedInside)
   endforeach()
   add_qt_test(QtGui.ScalarInclinationBoundaries GmatQtScalarInclinationTests "${CMAKE_CURRENT_SOURCE_DIR}/tests/KeplerBoundaryCases.json")
   add_qt_test(QtGui.ScalarAngleBoundaries GmatQtScalarAnglesTests "${CMAKE_CURRENT_SOURCE_DIR}/tests/ScalarAngleBoundaryCases.json")
   add_qt_test(QtGui.ScalarAnomalyCallers GmatQtScalarAnomalyTests "${CMAKE_CURRENT_SOURCE_DIR}/tests/ScalarAnomalyBoundaryCases.json")
   foreach(kepler_boundary_gui_case NearEquator NearRetroApsis)
      add_qt_test(QtGui.NasaOrbitDefinition${kepler_boundary_gui_case} GmatQtNasaOrbitDefinitionTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/Nasa${kepler_boundary_gui_case}DefinitionCases.json" Keplerian)
   endforeach()
   foreach(asymptote_elliptic_case IncomingAsymptote OutgoingAsymptote)
      add_qt_test(QtGui.NasaAsymptoteElliptic${asymptote_elliptic_case} GmatQtNasaAsymptoteEllipticTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaAsymptoteEllipticCases.json" ${asymptote_elliptic_case})
   endforeach()
   foreach(orbit_conversion_case Cartesian Keplerian ModifiedKeplerian Equinoctial SphericalAZFPA SphericalRADEC)
      add_qt_test(QtGui.NasaOrbitConversion${orbit_conversion_case} GmatQtNasaOrbitConversionTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaOrbitConversionCases.json" ${orbit_conversion_case})
   endforeach()
   foreach(orbit_extended_conversion_case Cartesian Keplerian ModifiedKeplerian Equinoctial SphericalAZFPA SphericalRADEC ModifiedEquinoctial AlternateEquinoctial Delaunay)
      add_qt_test(QtGui.NasaOrbitExtendedConversion${orbit_extended_conversion_case} GmatQtNasaOrbitExtendedConversionTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaOrbitExtendedConversionCases.json" ${orbit_extended_conversion_case})
   endforeach()
   foreach(orbit_hyperbolic_conversion_case Cartesian Keplerian ModifiedKeplerian SphericalAZFPA SphericalRADEC ModifiedEquinoctial IncomingAsymptote OutgoingAsymptote)
      add_qt_test(QtGui.NasaOrbitHyperbolicConversion${orbit_hyperbolic_conversion_case} GmatQtNasaOrbitHyperbolicConversionTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaOrbitHyperbolicConversionCases.json" ${orbit_hyperbolic_conversion_case})
   endforeach()
   foreach(epoch_definition_case A1ModJulian A1Gregorian TAIModJulian TAIGregorian UTCModJulian UTCGregorian TTModJulian TTGregorian TDBModJulian TDBGregorian)
      add_qt_test(QtGui.NasaEpochDefinition${epoch_definition_case} GmatQtNasaEpochDefinitionTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaEpochDefinitionCases.json" ${epoch_definition_case})
   endforeach()
   foreach(epoch_lifecycle_case TAIModJulian UTCGregorian)
      set(epoch_lifecycle_cases "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaEpochDefinitionCases.json")
      if(epoch_lifecycle_case STREQUAL "TAIModJulian")
         set(epoch_lifecycle_cases "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaEpochLifecycleCases.json")
      endif()
      add_qt_test(QtGui.NasaEpochLifecycle${epoch_lifecycle_case} GmatQtNasaEpochLifecycleTests "${qt_test_startup}" "${epoch_lifecycle_cases}" ${epoch_lifecycle_case})
   endforeach()
   foreach(epoch_clone_case Modify ChangeAll)
      add_qt_test(QtGui.NasaEpochClone${epoch_clone_case} GmatQtNasaEpochCloneTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaEpochDefinitionCases.json" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaEpochLifecycleCases.json" ${epoch_clone_case})
   endforeach()
   foreach(reverted_draft_case Epoch Variable)
      add_qt_test(QtGui.NasaRevertedDraft${reverted_draft_case} GmatQtNasaRevertedDraftTests "${qt_test_startup}" ${reverted_draft_case})
   endforeach()
   foreach(attitude_definition_case Euler123 Euler132 Euler213 Euler231 Euler312 Euler321 Euler121 Euler131 Euler212 Euler232 Euler313 Euler323 Quaternion DirectionCosineMatrix MRPs)
      add_qt_test(QtGui.NasaAttitudeDefinition${attitude_definition_case} GmatQtNasaAttitudeDefinitionTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaAttitudeDefinitionCases.json" ${attitude_definition_case})
   endforeach()
   foreach(report_output_case FixedLeft FixedRight WidthEight WidthOne PrecisionThree PrecisionFourteen PrecisionOne ZeroFillOn ZeroFillOff HeadersOn HeadersOff DelimiterComma DelimiterSemicolon DelimiterTab DelimiterSpace DelimiterPipe AppendFalse AppendTrue CommandVariable CommandArray CommandElement CommandString CommandProperty SubscriberAdd SubscriberWriteOff CommandWriteOff SubscriberToggle SolverAll SolverCurrent SolverNone HeadersFixedLeft HeadersFixedRight)
      add_qt_test(QtGui.NasaReportOutput${report_output_case} GmatQtNasaReportOutputTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaReportOutputCases.json" ${report_output_case})
   endforeach()
   foreach(orbital_parameter ReadEA ECC ReadMA RadApo RadPer SMA TA AOP AZI DEC DECV FPA INC RA RAAN RAV VMAG RMAG ReadHA SemilatusRectum)
      add_qt_test(QtGui.NasaOrbitalParameter${orbital_parameter} GmatQtNasaOrbitalParameterTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaOrbitalParameterCases.json" ${orbital_parameter})
   endforeach()
   foreach(scalar_inc_boundary NearPrograde NearRetrograde Equatorial Retrograde)
      add_qt_test(QtGui.NasaOrbitalParameterReadINC${scalar_inc_boundary} GmatQtNasaOrbitalParameterTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/ScalarInclinationCases.json" ${scalar_inc_boundary})
   endforeach()
   foreach(scalar_angle_gui InclinedApsis NearPrograde RetrogradeEquatorial CircularInclined CircularPrograde CircularRetrograde ProgradeEquatorial NearRetrograde)
      add_qt_test(QtGui.NasaOrbitalParameterAngles${scalar_angle_gui} GmatQtNasaOrbitalParameterTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/ScalarAngleGuiCases.json" ${scalar_angle_gui})
   endforeach()
   foreach(scalar_anomaly_gui EllipticNearPeri EllipticNearApo EllipticInbound CircularRetrograde CircularInclined HyperbolicOutbound HyperbolicInbound HyperbolicNearPeri)
      add_qt_test(QtGui.NasaOrbitalParameterAnomaly${scalar_anomaly_gui} GmatQtNasaOrbitalParameterTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/ScalarAnomalyGuiCases.json" ${scalar_anomaly_gui})
   endforeach()
   foreach(orbit_calculation BdotTEq BdotTEc BdotREq BdotREc BVectorAngleEq BVectorAngleEc BVectorMagEq BVectorMagEc OutgoingRHAEq OutgoingRHAEc OutgoingDHAEq OutgoingDHAEc)
      add_qt_test(QtGui.NasaOrbitCalculation${orbit_calculation} GmatQtNasaOrbitalParameterTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaOrbitCalculationCases.json" ${orbit_calculation})
   endforeach()
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      foreach(orbit_guide Axes Grid)
         add_test(NAME QtGui.NativeNasaOrbitGuide${orbit_guide} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaOrbitGuideTests> ${orbit_guide})
         set_tests_properties(QtGui.NativeNasaOrbitGuide${orbit_guide} PROPERTIES LABELS qt-gui TIMEOUT 90)
      endforeach()
   endif()
   add_qt_test(QtGui.NasaOrbitGuideRaster GmatQtNasaOrbitGuideTests GridRaster)
   set_tests_properties(QtGui.NasaOrbitGuideRaster PROPERTIES LABELS "qt-gui;qt-acceptance-offscreen")
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      foreach(orbit_star Resource Viewer)
         add_test(NAME QtGui.NativeNasaOrbitStarControls${orbit_star} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaOrbitStarControlTests> "${qt_test_startup}" ${orbit_star})
         set_tests_properties(QtGui.NativeNasaOrbitStarControls${orbit_star} PROPERTIES LABELS qt-gui TIMEOUT 120)
      endforeach()
   endif()
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN AND GMAT_QT_EXTERNAL_PLUGINS MATCHES "libVF13adOptimizer")
      add_test(NAME QtGui.NativeNasaOptimizeTwoControls COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtNasaOptimizeControlTests> "${qt_test_startup}")
      set_tests_properties(QtGui.NativeNasaOptimizeTwoControls PROPERTIES LABELS qt-gui TIMEOUT 120)
      foreach(vf_progress Forward Central)
         add_test(NAME QtGui.NativeNasaVF13adProgress${vf_progress} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaVf13adProgressTests> "${qt_test_startup}" ${vf_progress})
         set_tests_properties(QtGui.NativeNasaVF13adProgress${vf_progress} PROPERTIES LABELS qt-gui TIMEOUT 120)
      endforeach()
      add_test(NAME QtGui.NativeNasaUnitInputs COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtNasaUnitInputTests> "${qt_test_startup}")
      set_tests_properties(QtGui.NativeNasaUnitInputs PROPERTIES LABELS qt-gui TIMEOUT 150)
   endif()
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      foreach(event_brent_family Eclipse Contact Station)
         if(event_brent_family STREQUAL "Eclipse")
            set(event_brent_target GmatQtEventBrentEclipseTests)
         else()
            set(event_brent_target GmatQtEventBrentContactTests)
         endif()
         if(event_brent_family STREQUAL "Station")
            set(event_brent_fixture "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaStationEventCases.json")
         else()
            set(event_brent_fixture "${CMAKE_CURRENT_SOURCE_DIR}/tests/Nasa${event_brent_family}ResultCases.json")
         endif()
         file(READ "${event_brent_fixture}" event_brent_cases)
         string(JSON event_brent_count LENGTH "${event_brent_cases}" cases)
         math(EXPR event_brent_last "${event_brent_count} - 1")
         foreach(event_brent_index RANGE 0 ${event_brent_last})
            string(JSON event_brent_key GET "${event_brent_cases}" cases ${event_brent_index} key)
            foreach(event_brent_tolerance Coarse Fine)
               if(event_brent_tolerance STREQUAL "Coarse")
                  set(event_brent_seconds 1e-4)
               else()
                  set(event_brent_seconds 1e-6)
               endif()
               add_test(NAME QtGui.EventBrent${event_brent_family}${event_brent_key}${event_brent_tolerance} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
                  ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1 "GMAT_EVENT_ROOT_TOLERANCE=${event_brent_seconds}"
                  $<TARGET_FILE:${event_brent_target}> "${qt_test_startup}" "${event_brent_fixture}" ${event_brent_key})
               set_tests_properties(QtGui.EventBrent${event_brent_family}${event_brent_key}${event_brent_tolerance} PROPERTIES LABELS "qt-gui;qt-nasa" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
            endforeach()
         endforeach()
      endforeach()
      foreach(event_brent_auxiliary Intrusion Region)
         foreach(event_brent_tolerance Coarse Fine)
            if(event_brent_tolerance STREQUAL "Coarse")
               set(event_brent_seconds 1e-4)
            else()
               set(event_brent_seconds 1e-6)
            endif()
            add_test(NAME QtGui.EventBrentAuxiliary${event_brent_auxiliary}${event_brent_tolerance} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
               ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1 "GMAT_EVENT_ROOT_TOLERANCE=${event_brent_seconds}"
               $<TARGET_FILE:GmatQtEventBrentAuxiliaryTests> "${qt_test_startup}" ${event_brent_auxiliary})
            set_tests_properties(QtGui.EventBrentAuxiliary${event_brent_auxiliary}${event_brent_tolerance} PROPERTIES LABELS "qt-gui;qt-nasa" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
         endforeach()
      endforeach()
      foreach(save_filename_style Worksheet LegacyData)
         foreach(save_filename_size Single Multi)
            add_test(NAME QtGui.SaveFilenameAcceptance${save_filename_style}${save_filename_size} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
               ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
               $<TARGET_FILE:GmatQtSaveFilenameAcceptanceTests> "${qt_test_startup}" ${save_filename_style} ${save_filename_size})
            set_tests_properties(QtGui.SaveFilenameAcceptance${save_filename_style}${save_filename_size} PROPERTIES LABELS "qt-gui;qt-nasa" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
         endforeach()
      endforeach()
      foreach(spk_origin Earth Mars Probe)
         foreach(spk_epoch Spacecraft Explicit KernelStart)
            add_test(NAME QtGui.SpkOriginAcceptance${spk_origin}${spk_epoch} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
               ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
               $<TARGET_FILE:GmatQtSpkOriginAcceptanceTests> "${qt_test_startup}" ${spk_origin} ${spk_epoch})
            set_tests_properties(QtGui.SpkOriginAcceptance${spk_origin}${spk_epoch} PROPERTIES LABELS "qt-gui;qt-nasa" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
         endforeach()
      endforeach()
      foreach(bulirsch_floor_direction Forward Backward)
         add_test(NAME QtGui.BulirschFloorAcceptance${bulirsch_floor_direction} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtBulirschFloorAcceptanceTests> "${qt_test_startup}" ${bulirsch_floor_direction})
         set_tests_properties(QtGui.BulirschFloorAcceptance${bulirsch_floor_direction} PROPERTIES LABELS "qt-gui;qt-nasa" TIMEOUT 120 RESOURCE_LOCK gmat_qt_engine)
      endforeach()
      foreach(plot_playback_case OrbitView GroundTrack)
         add_test(NAME QtGui.PlotPlaybackRedraw${plot_playback_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtPlotPlaybackRedrawTests> "${qt_test_startup}" ${plot_playback_case})
         set_tests_properties(QtGui.PlotPlaybackRedraw${plot_playback_case} PROPERTIES LABELS "qt-gui;qt-nasa" TIMEOUT 120 RESOURCE_LOCK gmat_qt_engine)
      endforeach()
      add_test(NAME QtGui.NasaGroundIntegrationSkipBoundary COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtNasaGroundIntegrationSkipTests> "${qt_test_startup}")
      set_tests_properties(QtGui.NasaGroundIntegrationSkipBoundary PROPERTIES LABELS "qt-gui;qt-nasa-known-gap" TIMEOUT 180)
      add_test(NAME QtGui.AcceptedStepGranularity COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtAcceptedStepGranularityTests> "${qt_test_startup}")
      set_tests_properties(QtGui.AcceptedStepGranularity PROPERTIES LABELS "qt-gui;native-step-diagnostic" TIMEOUT 90)
      if(GMAT_QT_EXTERNAL_PLUGINS MATCHES "libVF13adOptimizer")
         foreach(vary_warning_case Gui Contract)
            add_test(NAME QtGui.NasaVaryWarning${vary_warning_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
               "${CMAKE_COMMAND}" -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
               $<TARGET_FILE:GmatQtNasaVaryWarningTests> "${qt_test_startup}" ${vary_warning_case})
            set_tests_properties(QtGui.NasaVaryWarning${vary_warning_case} PROPERTIES LABELS "qt-gui;qt-nasa-warning" TIMEOUT 120)
         endforeach()
      endif()
      add_test(NAME QtGui.PlotIntegrationSteps COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1 GMAT_QT_SOFTWARE_GL=1
         $<TARGET_FILE:GmatQtPlotIntegrationStepTests> "${qt_test_startup}")
      set_tests_properties(QtGui.PlotIntegrationSteps PROPERTIES LABELS "qt-gui;native-step-consumer" TIMEOUT 300)
      add_test(NAME QtGui.StepPublication COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1 GMAT_QT_SOFTWARE_GL=1
         $<TARGET_FILE:GmatQtStepPublicationTests> "${qt_test_startup}")
      set_tests_properties(QtGui.StepPublication PROPERTIES LABELS "qt-gui;native-step-contract" TIMEOUT 180)
      add_test(NAME QtGui.AcceptedStepTransactions COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1 GMAT_QT_SOFTWARE_GL=1
         $<TARGET_FILE:GmatQtAcceptedStepTransactionTests> "${qt_test_startup}")
      set_tests_properties(QtGui.AcceptedStepTransactions PROPERTIES LABELS "qt-gui;native-step-contract" TIMEOUT 150)
      add_test(NAME QtGui.StationCrossingKernel COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtStationCrossingKernelTests> "${qt_test_startup}")
      set_tests_properties(QtGui.StationCrossingKernel PROPERTIES LABELS "qt-gui;native-event-kernel" TIMEOUT 90)
      add_test(NAME QtGui.StationEventParameters COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1 GMAT_QT_SOFTWARE_GL=1
         $<TARGET_FILE:GmatQtStationEventParameterTests> "${qt_test_startup}")
      set_tests_properties(QtGui.StationEventParameters PROPERTIES LABELS "qt-gui;native-event-api" TIMEOUT 90)
      add_test(NAME QtGui.MultiTargetContactParameters COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1 GMAT_QT_SOFTWARE_GL=1
         $<TARGET_FILE:GmatQtMultiTargetContactParameterTests> "${qt_test_startup}")
      set_tests_properties(QtGui.MultiTargetContactParameters PROPERTIES LABELS "qt-gui;native-event-api" TIMEOUT 90)
      add_test(NAME QtGui.NativeNasaPlotCadence COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtNasaPlotCadenceTests> "${qt_test_startup}")
      set_tests_properties(QtGui.NativeNasaPlotCadence PROPERTIES LABELS qt-gui TIMEOUT 180)
      add_test(NAME QtGui.NativeNasaTrajectoryColors COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtNasaTrajectoryColorTests> "${qt_test_startup}")
      set_tests_properties(QtGui.NativeNasaTrajectoryColors PROPERTIES LABELS qt-gui TIMEOUT 180)
      add_test(NAME QtGui.NativeNasaPlotAxisSelection COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtNasaPlotAxisSelectionTests> "${qt_test_startup}")
      set_tests_properties(QtGui.NativeNasaPlotAxisSelection PROPERTIES LABELS qt-gui TIMEOUT 180)
   endif()
   foreach(assignment_case Sin Cos Tan ASin ACos ATan Log Log10 Exp DegToRad RadToDeg Norm Determinant Sqrt Abs Subtract Divide Power Parentheses RealLiteral Variable ReadableParameter ResourceExpression ArrayElement IntegerReal ATan2Q1 ATan2Q2 ATan2Q3 ATan2Q4 MatrixAdd MatrixSubtract MatrixMultiply Transpose Inverse InversePower ArrayCopy IndexLiteral IndexVariable SettableParameter StringLiteral StringCopy DoubleTranspose ScalarCell CellVariable CellArray CellExpression CellProperty)
      add_qt_test(QtGui.NasaAssignment${assignment_case} GmatQtNasaAssignmentTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaAssignmentCases.json" ${assignment_case})
   endforeach()
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      add_test(NAME QtGui.NativeNasaMarkPoint COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtNasaMarkPointTests> "${qt_test_startup}")
      set_tests_properties(QtGui.NativeNasaMarkPoint PROPERTIES LABELS qt-gui TIMEOUT 120)
   endif()
   foreach(command_mechanism_case For IfNoElse If While Vary VaryOptimize Achieve Target Optimize Minimize NonlinearConstraint Propagate Maneuver Report Toggle Global PenUp PenDown ClearPlot MarkPoint)
      add_qt_test(QtGui.NasaCommandMechanism${command_mechanism_case} GmatQtNasaCommandMechanismTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandMechanismCases.json" ${command_mechanism_case})
   endforeach()
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      foreach(command_panel_completion_case Save BeginFiniteBurn EndFiniteBurn)
         add_test(NAME QtGui.NativeNasaCommandPanelCompletion${command_panel_completion_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaCommandMechanismTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandCases.json" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandPanelCompletionCases.json" ${command_panel_completion_case})
         set_tests_properties(QtGui.NativeNasaCommandPanelCompletion${command_panel_completion_case} PROPERTIES LABELS qt-gui TIMEOUT 180)
      endforeach()
   endif()
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      foreach(clone_reference_case Barycenter ReportFile)
         add_test(NAME QtGui.NativeNasaCloneReference${clone_reference_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaCloneAllTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCloneReferenceCases.json" ${clone_reference_case})
         set_tests_properties(QtGui.NativeNasaCloneReference${clone_reference_case} PROPERTIES LABELS qt-gui TIMEOUT 240)
      endforeach()
      add_test(NAME QtGui.CloneCurrentReferenceBarycenter
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            $<TARGET_FILE:GmatQtCloneCurrentReferenceTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/CloneCurrentReferenceCases.json" Barycenter)
      set_tests_properties(QtGui.CloneCurrentReferenceBarycenter PROPERTIES LABELS qt-gui TIMEOUT 240 RESOURCE_LOCK gmat_qt_engine)
   endif()
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      foreach(bary_membership_case FirstJupiter PairJupiterNeptune LastVenus MiddleNeptune Clear)
         add_test(NAME QtGui.NativeNasaBaryMembership${bary_membership_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaBaryMembershipTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaBaryMembershipCases.json" ${bary_membership_case})
         set_tests_properties(QtGui.NativeNasaBaryMembership${bary_membership_case} PROPERTIES LABELS qt-gui TIMEOUT 180)
      endforeach()
   endif()
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      foreach(if_parent_control_case ForIfParent IfIfParent IfElseIfParent WhileIfParent)
         add_test(NAME QtGui.NativeNasaIfParentControl${if_parent_control_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaControlTreeTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandMechanismCases.json" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaIfParentCases.json" ${if_parent_control_case})
         set_tests_properties(QtGui.NativeNasaIfParentControl${if_parent_control_case} PROPERTIES LABELS qt-gui TIMEOUT 240)
      endforeach()
      foreach(if_parent_solver_case TargetIfParent OptimizeIfParent)
         add_test(NAME QtGui.NativeNasaIfParentSolver${if_parent_solver_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaSolverTreeTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandReferenceCases.json" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaIfParentCases.json" ${if_parent_solver_case})
         set_tests_properties(QtGui.NativeNasaIfParentSolver${if_parent_solver_case} PROPERTIES LABELS qt-gui TIMEOUT 240)
      endforeach()
   endif()
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      foreach(while_parent_control_case ForWhileParent IfWhileParent IfElseWhileParent WhileWhileParent)
         add_test(NAME QtGui.NativeNasaWhileParentControl${while_parent_control_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaControlTreeTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandMechanismCases.json" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaWhileParentCases.json" ${while_parent_control_case})
         set_tests_properties(QtGui.NativeNasaWhileParentControl${while_parent_control_case} PROPERTIES LABELS qt-gui TIMEOUT 240)
      endforeach()
      foreach(while_parent_solver_case TargetWhileParent OptimizeWhileParent)
         add_test(NAME QtGui.NativeNasaWhileParentSolver${while_parent_solver_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaSolverTreeTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandReferenceCases.json" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaWhileParentCases.json" ${while_parent_solver_case})
         set_tests_properties(QtGui.NativeNasaWhileParentSolver${while_parent_solver_case} PROPERTIES LABELS qt-gui TIMEOUT 240)
      endforeach()
   endif()
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      foreach(else_parent_control_case ForElseParent IfElseParent IfElseElseParent WhileElseParent)
         add_test(NAME QtGui.NativeNasaElseParentControl${else_parent_control_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaControlTreeTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandMechanismCases.json" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaElseParentCases.json" ${else_parent_control_case})
         set_tests_properties(QtGui.NativeNasaElseParentControl${else_parent_control_case} PROPERTIES LABELS qt-gui TIMEOUT 240)
      endforeach()
      foreach(else_parent_solver_case TargetElseParent OptimizeElseParent)
         add_test(NAME QtGui.NativeNasaElseParentSolver${else_parent_solver_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaSolverTreeTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandReferenceCases.json" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaElseParentCases.json" ${else_parent_solver_case})
         set_tests_properties(QtGui.NativeNasaElseParentSolver${else_parent_solver_case} PROPERTIES LABELS qt-gui TIMEOUT 240)
      endforeach()
   endif()
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      foreach(else_append_control_case ForElseParent IfElseParent IfElseElseParent WhileElseParent)
         add_test(NAME QtGui.NativeNasaElseAppendControl${else_append_control_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaControlTreeTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandMechanismCases.json" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaElseAppendCases.json" ${else_append_control_case})
         set_tests_properties(QtGui.NativeNasaElseAppendControl${else_append_control_case} PROPERTIES LABELS qt-gui TIMEOUT 240)
      endforeach()
      foreach(else_append_solver_case TargetElseParent OptimizeElseParent)
         add_test(NAME QtGui.NativeNasaElseAppendSolver${else_append_solver_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaSolverTreeTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandReferenceCases.json" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaElseAppendCases.json" ${else_append_solver_case})
         set_tests_properties(QtGui.NativeNasaElseAppendSolver${else_append_solver_case} PROPERTIES LABELS qt-gui TIMEOUT 240)
      endforeach()
   endif()
   foreach(panel_mechanism_case ChemicalTank ChemicalThruster GroundStation ImpulsiveBurn Barycenter Propagator DifferentialCorrector XYPlot ReportFile SpacecraftEpoch SpacecraftAttitude SpacecraftMass SpacecraftVisual)
      add_qt_test(QtGui.NasaPanelMechanism${panel_mechanism_case} GmatQtNasaPanelMechanismTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceCases.json" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaPanelMechanismCases.json" ${panel_mechanism_case})
      add_qt_test(QtGui.NasaApplyState${panel_mechanism_case} GmatQtNasaApplyStateTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceCases.json" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaPanelMechanismCases.json" ${panel_mechanism_case})
   endforeach()
   foreach(impulsive_frame_case Body NamedEcliptic NamedObject ProbeVNB ProbeLVLH ProbeMJ2000Eq)
      add_qt_test(QtGui.NasaImpulsiveFrame${impulsive_frame_case} GmatQtNasaImpulsiveFrameTests "${qt_test_startup}" ${impulsive_frame_case})
   endforeach()
   foreach(thruster_integration_case Regulated BlowDown VariableIsp MassOff DutySwitch ScaleSwitch)
      add_qt_test(QtGui.NasaThrusterIntegration${thruster_integration_case} GmatQtNasaThrusterIntegrationTests "${qt_test_startup}" ${thruster_integration_case})
   endforeach()
   foreach(thruster_frame_case MJ2000Eq EarthVNB EarthLVLH ProbeVNB ProbeLVLH Body NamedEcliptic NamedObject)
      add_qt_test(QtGui.NasaThrusterFrame${thruster_frame_case} GmatQtNasaThrusterFrameTests "${qt_test_startup}" ${thruster_frame_case})
   endforeach()
   foreach(polynomial_case Pressure Temperature Coupled General Duty Scale Domain)
      add_qt_test(QtGui.NasaThrusterPolynomial${polynomial_case} GmatQtNasaThrusterPolynomialTests "${qt_test_startup}" ${polynomial_case})
   endforeach()
   foreach(tank_parameter_case Pressure Volume FuelDensity FuelMass Temperature RefTemperature BlowDown Unattached Static NegativeAllowed NegativeRejected)
      add_qt_test(QtGui.NasaTankParameter${tank_parameter_case} GmatQtNasaTankParameterTests "${qt_test_startup}" ${tank_parameter_case})
   endforeach()
   foreach(geodetic_case Altitude Latitude Longitude LST MHA)
      add_qt_test(QtGui.NasaReadonlyGeodetic${geodetic_case} GmatQtNasaReadonlyGeodeticTests "${qt_test_startup}" ${geodetic_case})
   endforeach()
   foreach(beta_origin Earth Mars)
      add_qt_test(QtGui.NasaBetaAngle${beta_origin} GmatQtNasaBetaAngleTests "${qt_test_startup}" ${beta_origin})
   endforeach()
   foreach(stm_parameter_direction forward backward)
      add_qt_test(QtGui.NasaStmParameter${stm_parameter_direction} GmatQtNasaStmParameterTests "${qt_test_startup}" ${stm_parameter_direction})
   endforeach()
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      add_test(NAME QtGui.StmSelectedFrame COMMAND "${Python3_EXECUTABLE}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
         "$<TARGET_FILE:GmatQtStmSelectedFrameTests>" "${qt_test_startup}")
      set_tests_properties(QtGui.StmSelectedFrame PROPERTIES LABELS qt-gui TIMEOUT 180
         RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endif()
   foreach(function_definition_case Duplicate Distinct Three)
      add_qt_test(QtGui.NasaFunctionDefinition${function_definition_case} GmatQtNasaFunctionDefinitionTests "${qt_test_startup}" ${function_definition_case})
   endforeach()
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      foreach(body_close_case Earth Sun Mercury Venus Luna Mars Jupiter Uranus Neptune Pluto Asteroid Comet Planet)
         add_test(NAME QtGui.NativeNasaBodyClose${body_close_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaBodyCloseTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaBodyScriptCases.json" ${body_close_case})
         set_tests_properties(QtGui.NativeNasaBodyClose${body_close_case} PROPERTIES LABELS qt-gui TIMEOUT 120)
      endforeach()
      add_test(NAME QtGui.NativeNasaFunctionValidationIsolation COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtNasaFunctionValidationIsolationTests> "${qt_test_startup}")
      set_tests_properties(QtGui.NativeNasaFunctionValidationIsolation PROPERTIES LABELS qt-gui TIMEOUT 180)
      foreach(function_validation_case Used Unused Nested)
         add_test(NAME QtGui.NativeNasaFunctionValidation${function_validation_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaFunctionValidationTests> "${qt_test_startup}" ${function_validation_case})
         set_tests_properties(QtGui.NativeNasaFunctionValidation${function_validation_case} PROPERTIES LABELS qt-gui TIMEOUT 180)
      endforeach()
      foreach(function_declaration_case Straight Nested)
         add_test(NAME QtGui.NativeNasaFunctionDeclaration${function_declaration_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaFunctionDeclarationTests> "${qt_test_startup}" ${function_declaration_case})
         set_tests_properties(QtGui.NativeNasaFunctionDeclaration${function_declaration_case} PROPERTIES LABELS qt-gui TIMEOUT 180)
      endforeach()
      add_test(NAME QtGui.NativeNasaBurnCanonicalParameters COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtNasaBurnCanonicalParameterTests> "${qt_test_startup}")
      set_tests_properties(QtGui.NativeNasaBurnCanonicalParameters PROPERTIES LABELS qt-gui TIMEOUT 180)
      foreach(function_prop_global_case Existing Created)
         add_test(NAME QtGui.NativeNasaFunctionPropagatorGlobal${function_prop_global_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaFunctionPropagatorGlobalTests> "${qt_test_startup}" ${function_prop_global_case})
         set_tests_properties(QtGui.NativeNasaFunctionPropagatorGlobal${function_prop_global_case} PROPERTIES LABELS qt-gui TIMEOUT 300)
      endforeach()
      foreach(body_appearance_case Earth Sun Mercury Venus Luna Mars Jupiter Saturn Uranus Neptune Pluto Asteroid Comet Planet Moon)
         add_test(NAME QtGui.NativeNasaBodyAppearance${body_appearance_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaBodyAppearanceTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaBodyControlCases.json" ${body_appearance_case})
         set_tests_properties(QtGui.NativeNasaBodyAppearance${body_appearance_case} PROPERTIES LABELS qt-gui TIMEOUT 300)
      endforeach()
      foreach(body_control_case Earth Sun Mercury Venus Luna Mars Jupiter Saturn Uranus Neptune Pluto Asteroid Comet Planet Moon)
         add_test(NAME QtGui.NativeNasaBodyControl${body_control_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaBodyControlTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaBodyControlCases.json" ${body_control_case})
         set_tests_properties(QtGui.NativeNasaBodyControl${body_control_case} PROPERTIES LABELS qt-gui TIMEOUT 300)
      endforeach()
      foreach(body_mechanism_case Earth Sun Mercury Venus Luna Mars Jupiter Uranus Neptune Pluto Asteroid Comet Planet)
         add_test(NAME QtGui.NativeNasaBodyMechanism${body_mechanism_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaBodyMechanismTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaBodyScriptCases.json" ${body_mechanism_case})
         set_tests_properties(QtGui.NativeNasaBodyMechanism${body_mechanism_case} PROPERTIES LABELS qt-gui TIMEOUT 150)
      endforeach()
      foreach(ephemeris_direction_case Code500Reversal OemForwardReverse OemBackwardReverse)
         add_test(NAME QtGui.NativeNasaEphemerisDirection${ephemeris_direction_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaEphemerisDirectionTests> "${qt_test_startup}" ${ephemeris_direction_case})
         set_tests_properties(QtGui.NativeNasaEphemerisDirection${ephemeris_direction_case} PROPERTIES LABELS qt-gui TIMEOUT 120)
      endforeach()
      foreach(report_loop_case Precision Presentation FilenameTypes)
         add_test(NAME QtGui.NativeNasaReportLoop${report_loop_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaReportLoopTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaReportLoopCases.json" ${report_loop_case})
         set_tests_properties(QtGui.NativeNasaReportLoop${report_loop_case} PROPERTIES LABELS qt-gui TIMEOUT 180)
      endforeach()
      foreach(clone_all_case Attitude Mass Visual Tank Thruster Burn DC XYPlot)
         add_test(NAME QtGui.NativeNasaCloneAll${clone_all_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaCloneAllTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCloneAllCases.json" ${clone_all_case})
         set_tests_properties(QtGui.NativeNasaCloneAll${clone_all_case} PROPERTIES LABELS qt-gui TIMEOUT 300)
      endforeach()
      foreach(subscriber_global_loop_mode Toggle Global)
         add_test(NAME QtGui.NativeNasaSubscriberGlobalLoop${subscriber_global_loop_mode} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaSubscriberGlobalLoopTests> "${qt_test_startup}" ${subscriber_global_loop_mode})
         set_tests_properties(QtGui.NativeNasaSubscriberGlobalLoop${subscriber_global_loop_mode} PROPERTIES LABELS qt-gui TIMEOUT 240)
      endforeach()
      foreach(burn_object_loop_mode Impulse Duty Scale)
         add_test(NAME QtGui.NativeNasaBurnObjectLoop${burn_object_loop_mode} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaBurnObjectLoopTests> "${qt_test_startup}" ${burn_object_loop_mode})
         set_tests_properties(QtGui.NativeNasaBurnObjectLoop${burn_object_loop_mode} PROPERTIES LABELS qt-gui TIMEOUT 240)
      endforeach()
      foreach(conditional_object_kind Variable Array Property)
         add_test(NAME QtGui.NativeNasaConditionalObjectLoop${conditional_object_kind} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaConditionalObjectLoopTests> "${qt_test_startup}" ${conditional_object_kind})
         set_tests_properties(QtGui.NativeNasaConditionalObjectLoop${conditional_object_kind} PROPERTIES LABELS qt-gui TIMEOUT 180)
      endforeach()
      foreach(solver_many_case VaryTarget VaryOptimize Achieve Minimize NonlinearConstraint)
         add_test(NAME QtGui.NativeNasaSolverMany${solver_many_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaSolverManyTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSolverManyCases.json" ${solver_many_case})
         set_tests_properties(QtGui.NativeNasaSolverMany${solver_many_case} PROPERTIES LABELS qt-gui TIMEOUT 240)
      endforeach()
      foreach(solver_leaf_case VaryTargetBranchAppend VaryOptimizeBranchAppend AchieveBranchAppend AchieveEndBefore MinimizeBranchAppend MinimizeBlockAfter MinimizeBlockBefore MinimizeEndAfter MinimizeEndBefore MinimizeLeafAfter MinimizeLeafBefore NonlinearConstraintBranchAppend NonlinearConstraintBlockAfter NonlinearConstraintBlockBefore NonlinearConstraintEndAfter NonlinearConstraintEndBefore NonlinearConstraintLeafAfter NonlinearConstraintLeafBefore)
         add_test(NAME QtGui.NativeNasaSolverLeaf${solver_leaf_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaSolverLeafTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSolverLeafCases.json" ${solver_leaf_case})
         set_tests_properties(QtGui.NativeNasaSolverLeaf${solver_leaf_case} PROPERTIES LABELS qt-gui TIMEOUT 240)
         # NASA's menu and native interpreter disagree on nested solver leaves.
         # Preserve these positive hypotheses/assertions as explicit coverage gaps.
         if(NOT solver_leaf_case MATCHES "(BlockBefore|BlockAfter|EndAfter)$")
            set_tests_properties(QtGui.NativeNasaSolverLeaf${solver_leaf_case} PROPERTIES DISABLED TRUE LABELS "qt-gui;qt-acceptance-source-conflict")
            # Separate native-conformance regression; never count the unchanged
            # disabled positive hypothesis as having executed or passed.
            add_test(NAME QtGui.NativeNasaSolverNestingRejection${solver_leaf_case}
               COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
               ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
               $<TARGET_FILE:GmatQtNasaSolverNestingRejectionTests> "${qt_test_startup}"
               "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSolverLeafCases.json" ${solver_leaf_case})
            set_tests_properties(QtGui.NativeNasaSolverNestingRejection${solver_leaf_case}
               PROPERTIES LABELS "qt-gui;qt-acceptance-native-conformance" TIMEOUT 120)
         endif()
      endforeach()
      foreach(solver_menu_case Target OptimizeAddObjective OptimizeCapacity Commands)
         add_test(NAME QtGui.NativeNasaSolverMenuCatalogue${solver_menu_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaSolverMenuCatalogueTests> "${qt_test_startup}" ${solver_menu_case})
         set_tests_properties(QtGui.NativeNasaSolverMenuCatalogue${solver_menu_case} PROPERTIES LABELS qt-gui TIMEOUT 240)
      endforeach()
      foreach(solver_context_case Root Target OptimizeAddObjective OptimizeCapacity)
         add_test(NAME QtGui.NativeNasaSolverContext${solver_context_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaSolverContextTests> "${qt_test_startup}" ${solver_context_case})
         set_tests_properties(QtGui.NativeNasaSolverContext${solver_context_case} PROPERTIES LABELS qt-gui TIMEOUT 240)
      endforeach()
      foreach(solver_tree_family Target Optimize)
         foreach(solver_tree_group Root Boundary Interior)
            add_test(NAME QtGui.NativeNasaSolverTree${solver_tree_family}${solver_tree_group} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
               ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
               $<TARGET_FILE:GmatQtNasaSolverTreeTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandReferenceCases.json" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSolverTreeCases.json" ${solver_tree_family}${solver_tree_group})
            set_tests_properties(QtGui.NativeNasaSolverTree${solver_tree_family}${solver_tree_group} PROPERTIES LABELS qt-gui TIMEOUT 180)
         endforeach()
      endforeach()
      foreach(command_tree_family Propagate Maneuver Report Toggle Save BeginFiniteBurn EndFiniteBurn Global)
         foreach(command_tree_group Root Boundary Interior)
            add_test(NAME QtGui.NativeNasaCommandTree${command_tree_family}${command_tree_group} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
               ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
               $<TARGET_FILE:GmatQtNasaCommandTreeTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandReferenceCases.json" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandTreeCases.json" ${command_tree_family}${command_tree_group})
            set_tests_properties(QtGui.NativeNasaCommandTree${command_tree_family}${command_tree_group} PROPERTIES LABELS qt-gui TIMEOUT 150)
         endforeach()
      endforeach()
      foreach(save_tree_policy Worksheet LegacyData)
         foreach(save_tree_position Root Boundary Interior)
            add_test(NAME QtGui.SaveTree${save_tree_policy}${save_tree_position}
               COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
                  "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
                  $<TARGET_FILE:GmatQtSaveTree${save_tree_policy}Tests> "${qt_test_startup}"
                  "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandReferenceCases.json"
                  "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandTreeCases.json" Save${save_tree_position})
            set_tests_properties(QtGui.SaveTree${save_tree_policy}${save_tree_position} PROPERTIES
               LABELS "qt-gui;qt-save-policy" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
         endforeach()
      endforeach()
      foreach(object_selection_case Save Global)
         add_test(NAME QtGui.NativeNasaObjectSelection${object_selection_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaObjectSelectionTests> "${qt_test_startup}" ${object_selection_case})
         set_tests_properties(QtGui.NativeNasaObjectSelection${object_selection_case} PROPERTIES LABELS qt-gui TIMEOUT 150)
      endforeach()
      foreach(builtin_ssb_case DE405 SPK421)
         add_test(NAME QtGui.NativeNasaBuiltinSsb${builtin_ssb_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaBuiltinSsbTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaBuiltinSsbCases.json" ${builtin_ssb_case} $<TARGET_FILE:GmatQtNasaSsbOracle>)
         set_tests_properties(QtGui.NativeNasaBuiltinSsb${builtin_ssb_case} PROPERTIES LABELS qt-gui TIMEOUT 150)
      endforeach()
      foreach(frame_delete_case EarthMJ2000Eq EarthMJ2000Ec EarthFixed EarthICRF ResourceReference CommandReference)
         add_test(NAME QtGui.NativeNasaFrameDelete${frame_delete_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaFrameDeleteTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFrameDeleteCases.json" ${frame_delete_case})
         set_tests_properties(QtGui.NativeNasaFrameDelete${frame_delete_case} PROPERTIES LABELS qt-gui TIMEOUT 120)
      endforeach()
      foreach(body_open_case Sun Mercury Venus Earth Luna Mars Jupiter Uranus Neptune Pluto Saturn Asteroid Comet Planet)
         set(body_open_cases "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaClosedLoadCases.json")
         if(body_open_case STREQUAL "Saturn")
            set(body_open_cases "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaBodyScriptCases.json")
         endif()
         add_test(NAME QtGui.NativeNasaBodyOpen${body_open_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaBodyOpenTests> "${qt_test_startup}" "${body_open_cases}" ${body_open_case})
         set_tests_properties(QtGui.NativeNasaBodyOpen${body_open_case} PROPERTIES LABELS qt-gui TIMEOUT 120)
      endforeach()
      foreach(closed_load_case Sun Mercury Venus Earth Luna Mars Jupiter Uranus Neptune Pluto Asteroid Comet Planet SpacecraftVisual)
         add_test(NAME QtGui.NativeNasaClosedLoad${closed_load_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaClosedLoadTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaClosedLoadCases.json" ${closed_load_case})
         set_tests_properties(QtGui.NativeNasaClosedLoad${closed_load_case} PROPERTIES LABELS qt-gui TIMEOUT 180)
      endforeach()
      foreach(user_body_clone_case IN ITEMS Asteroid Comet Planet Moon)
         add_test(NAME QtGui.NativeNasaUserBodyClone${user_body_clone_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaUserBodyCloneTests>" "${qt_test_startup}" ${user_body_clone_case})
         set_tests_properties(QtGui.NativeNasaUserBodyClone${user_body_clone_case} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
      foreach(user_body_default_clone_case IN ITEMS Asteroid Comet Planet Moon)
         add_test(NAME QtGui.NativeNasaUserBodyDefaultClone${user_body_default_clone_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaUserBodyDefaultCloneTests>" "${qt_test_startup}" ${user_body_default_clone_case})
         set_tests_properties(QtGui.NativeNasaUserBodyDefaultClone${user_body_default_clone_case} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
      foreach(user_body_rename_case IN ITEMS Asteroid Comet Planet Moon)
         add_test(NAME QtGui.NativeNasaUserBodyRename${user_body_rename_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaUserBodyRenameTests>" "${qt_test_startup}" ${user_body_rename_case})
         set_tests_properties(QtGui.NativeNasaUserBodyRename${user_body_rename_case} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
      foreach(user_body_delete_case IN ITEMS Asteroid Comet Planet Moon)
         add_test(NAME QtGui.NativeNasaUserBodyDelete${user_body_delete_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaUserBodyDeleteTests>" "${qt_test_startup}" ${user_body_delete_case})
         set_tests_properties(QtGui.NativeNasaUserBodyDelete${user_body_delete_case} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
      foreach(numerical_capacity_case IN ITEMS Independent16 Synchronized16 Independent128 Synchronized128)
         add_test(NAME QtGui.NativeNasaNumericalCapacity${numerical_capacity_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaNumericalCapacityTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaNumericalCapacityCases.json" ${numerical_capacity_case})
         set_tests_properties(QtGui.NativeNasaNumericalCapacity${numerical_capacity_case} PROPERTIES LABELS qt-gui TIMEOUT 300 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
      foreach(fk5_dynamics_case IN ITEMS ImpulseFK5J2000 ImpulseICRFJ2000 ThrustFK5J2000 ThrustICRFJ2000 ImpulseFK5Later ImpulseICRFLater ThrustFK5Later ThrustICRFLater)
         add_test(NAME QtGui.NativeNasaFk5Dynamics${fk5_dynamics_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFk5DynamicsTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/Fk5DynamicsCases.json" ${fk5_dynamics_case} "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/Fk5DynamicsOracle.py" "${CMAKE_SOURCE_DIR}/application/data/icrf/ICRF_Table.txt")
         set_tests_properties(QtGui.NativeNasaFk5Dynamics${fk5_dynamics_case} PROPERTIES LABELS qt-gui TIMEOUT 240 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
      foreach(force_inventory_case IN ITEMS Basic Owned)
         add_test(NAME QtGui.NativeNasaForceControlInventory${force_inventory_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaForceControlInventoryTests>" "${qt_test_startup}" ${force_inventory_case} "${CMAKE_CURRENT_SOURCE_DIR}/tests/ForceControlInventoryCases.json")
         set_tests_properties(QtGui.NativeNasaForceControlInventory${force_inventory_case} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
      foreach(hardware_unit_case IN ITEMS BurnPrimary ChemicalPrimary ElectricPrimary ChemicalCoefficients)
         add_test(NAME QtGui.NativeNasaHardwareUnits${hardware_unit_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaHardwareUnitTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/HardwareUnitCases.json" ${hardware_unit_case})
         set_tests_properties(QtGui.NativeNasaHardwareUnits${hardware_unit_case} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
      foreach(dimensionless_input_group Scalars Directions Orbit Attitude Bodies)
         add_test(NAME QtGui.NativeDimensionlessUnits${dimensionless_input_group}
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
               "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
               "$<TARGET_FILE:GmatQtDimensionlessInputUnitTests>" "${qt_test_startup}"
               "${CMAKE_CURRENT_SOURCE_DIR}/tests/DimensionlessInputUnitCases.json" ${dimensionless_input_group})
         set_tests_properties(QtGui.NativeDimensionlessUnits${dimensionless_input_group} PROPERTIES LABELS "qt-gui;qt-units"
            TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
      add_test(NAME QtGui.NativeEstimatorDimensionlessUnits
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtDimensionlessInputUnitTests>" "${qt_test_startup}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/EstimatorDimensionlessUnitCases.json" EstimatorRatios)
      set_tests_properties(QtGui.NativeEstimatorDimensionlessUnits PROPERTIES LABELS "qt-gui;qt-units"
         TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      foreach(model_unit_group NormalizedModels SolarCoefficients)
         add_test(NAME QtGui.NativeModelUnits${model_unit_group}
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
               "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
               "$<TARGET_FILE:GmatQtDimensionlessInputUnitTests>" "${qt_test_startup}"
               "${CMAKE_CURRENT_SOURCE_DIR}/tests/NormalizedModelUnitCases.json" ${model_unit_group})
         set_tests_properties(QtGui.NativeModelUnits${model_unit_group} PROPERTIES LABELS "qt-gui;qt-units"
            TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
      add_test(NAME QtGui.NativeModelUnitsAdaptiveRatios
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtDimensionlessInputUnitTests>" "${qt_test_startup}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/AdaptiveRatioUnitCases.json" NormalizedModels)
      set_tests_properties(QtGui.NativeModelUnitsAdaptiveRatios PROPERTIES LABELS "qt-gui;qt-units"
         TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      foreach(body_unit_group BodyOffsetPilot BodyOffsets BodyPhysical)
         add_test(NAME QtGui.NativeBodyUnits${body_unit_group}
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
               "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
               "$<TARGET_FILE:GmatQtDimensionlessInputUnitTests>" "${qt_test_startup}"
               "${CMAKE_CURRENT_SOURCE_DIR}/tests/BodyPhysicalUnitCases.json" ${body_unit_group})
         set_tests_properties(QtGui.NativeBodyUnits${body_unit_group} PROPERTIES LABELS "qt-gui;qt-units"
            TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
      foreach(hardware_origin_group HardwareOriginPilot HardwareOrigins TankPhysical)
         add_test(NAME QtGui.NativeHardwareUnits${hardware_origin_group}
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
               "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
               "$<TARGET_FILE:GmatQtDimensionlessInputUnitTests>" "${qt_test_startup}"
               "${CMAKE_CURRENT_SOURCE_DIR}/tests/HardwareOriginUnitCases.json" ${hardware_origin_group})
         set_tests_properties(QtGui.NativeHardwareUnits${hardware_origin_group} PROPERTIES LABELS "qt-gui;qt-units"
            TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
      add_test(NAME QtGui.NativeElectricCoefficientUnits
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
         "$<TARGET_FILE:GmatQtElectricCoefficientUnitTests>" "${qt_test_startup}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/ElectricPowerUnitCases.json")
      add_test(NAME QtGui.NativePowerSystemUnits
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
         "$<TARGET_FILE:GmatQtDimensionlessInputUnitTests>" "${qt_test_startup}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/PowerSystemUnitCases.json" PowerSystemUnits)
      add_test(NAME QtGui.NativeElectricCoefficientUnitsSwitch
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
         "$<TARGET_FILE:GmatQtElectricCoefficientUnitTests>" "${qt_test_startup}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/ElectricPowerUnitCases.json" Switch)
      set_tests_properties(QtGui.NativeElectricCoefficientUnits QtGui.NativeElectricCoefficientUnitsSwitch QtGui.NativePowerSystemUnits PROPERTIES
         LABELS "qt-gui;qt-units" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      foreach(spacecraft_unit_group IN ITEMS OrbitMissing OrbitVisible MassRotation LocalOffsets)
         add_test(NAME QtGui.NativeSpacecraftUnits${spacecraft_unit_group}
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtDimensionlessInputUnitTests>" "${qt_test_startup}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/SpacecraftPhysicalUnitCases.json" Spacecraft${spacecraft_unit_group})
         set_tests_properties(QtGui.NativeSpacecraftUnits${spacecraft_unit_group} PROPERTIES
            LABELS "qt-gui;qt-units" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      endforeach()
      foreach(timing_unit_group IN ITEMS TimingHardware FovGeometry StationAmbient StationGeometry RadioFrequency)
         add_test(NAME QtGui.NativeTimingGeometryUnits${timing_unit_group}
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtDimensionlessInputUnitTests>" "${qt_test_startup}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/TimingGeometryUnitCases.json" ${timing_unit_group})
         set_tests_properties(QtGui.NativeTimingGeometryUnits${timing_unit_group} PROPERTIES
            LABELS "qt-gui;qt-units" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      endforeach()
      add_test(NAME QtGui.NativeTimingGeometryUnitsTimingHardwareRepair
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
         "$<TARGET_FILE:GmatQtDimensionlessInputUnitTests>" "${qt_test_startup}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/TimingRepairUnitCases.json" TimingHardwareRepair)
      set_tests_properties(QtGui.NativeTimingGeometryUnitsTimingHardwareRepair PROPERTIES
         LABELS "qt-gui;qt-units" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtGui.NativePolynomialArrayUnits
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
         "$<TARGET_FILE:GmatQtPolynomialArrayUnitTests>" "${qt_test_startup}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/PolynomialArrayUnitCases.json")
      set_tests_properties(QtGui.NativePolynomialArrayUnits PROPERTIES
         LABELS "qt-gui;qt-units" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      foreach(error_unit_mode IN ITEMS Static Switch Testing)
         add_test(NAME QtGui.NativeErrorModelUnits${error_unit_mode}
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtErrorModelUnitTests>" "${qt_test_startup}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/ErrorModelUnitCases.json" ${error_unit_mode})
         set_tests_properties(QtGui.NativeErrorModelUnits${error_unit_mode} PROPERTIES
            LABELS "qt-gui;qt-units" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      endforeach()
      add_test(NAME QtGui.NativeGeometryArrayUnits
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
         "$<TARGET_FILE:GmatQtGeometryArrayUnitTests>" "${qt_test_startup}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/GeometryArrayUnitCases.json")
      set_tests_properties(QtGui.NativeGeometryArrayUnits PROPERTIES
         LABELS "qt-gui;qt-units" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      foreach(count_unit_group IN ITEMS Limits Presentation)
         add_test(NAME QtGui.NativeCountInputUnits${count_unit_group}
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtDimensionlessInputUnitTests>" "${qt_test_startup}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/CountInputUnitCases.json" Count${count_unit_group})
         set_tests_properties(QtGui.NativeCountInputUnits${count_unit_group} PROPERTIES
            LABELS "qt-gui;qt-units" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      endforeach()
      foreach(context_unit_group IN ITEMS ResidualUnits OptimizerUnits PropagatorUnits ThinningUnits)
         add_test(NAME QtGui.NativeContextualUnits${context_unit_group}
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtDimensionlessInputUnitTests>" "${qt_test_startup}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/ContextualUnitCases.json" ${context_unit_group})
         set_tests_properties(QtGui.NativeContextualUnits${context_unit_group} PROPERTIES
            LABELS "qt-gui;qt-units" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      endforeach()
      foreach(terminal_unit_group IN ITEMS IdentifierUnits MessagePrecisionUnit CoordinateEpochUnits)
         add_test(NAME QtGui.NativeTerminalUnits${terminal_unit_group}
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtDimensionlessInputUnitTests>" "${qt_test_startup}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/TerminalUnitCases.json" ${terminal_unit_group})
         set_tests_properties(QtGui.NativeTerminalUnits${terminal_unit_group} PROPERTIES
            LABELS "qt-gui;qt-units" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      endforeach()
      foreach(delta_unit_group IN ITEMS NewScalarUnits UserBodyOrbitUnits NewDimensionlessUnits OptionalSolverUnits MinimumToleranceUnits)
         add_test(NAME QtGui.NativeCurrentInputDeltaUnits${delta_unit_group}
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
               "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
               "$<TARGET_FILE:GmatQtDimensionlessInputUnitTests>" "${qt_test_startup}"
               "${CMAKE_CURRENT_SOURCE_DIR}/tests/CurrentInputDeltaUnitCases.json" ${delta_unit_group})
         set_tests_properties(QtGui.NativeCurrentInputDeltaUnits${delta_unit_group} PROPERTIES
            LABELS "qt-gui;qt-units" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      endforeach()
      add_test(NAME QtGui.NativeCommandInputUnits
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtCommandUnitDisplayTests>" "${qt_test_startup}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/CommandInputUnitCases.json")
      set_tests_properties(QtGui.NativeCommandInputUnits PROPERTIES LABELS "qt-gui;qt-units" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtGui.NativeAncillaryInputUnits
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtAncillaryUnitDisplayTests>" "${qt_test_startup}")
      set_tests_properties(QtGui.NativeAncillaryInputUnits PROPERTIES LABELS "qt-gui;qt-units" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtGui.NativePickerInputUnits
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtPickerUnitDisplayTests>" "${qt_test_startup}")
      set_tests_properties(QtGui.NativePickerInputUnits PROPERTIES LABELS "qt-gui;qt-units" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtGui.NativeDataDisplayUnits
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtDataDisplayUnitTests>" "${qt_test_startup}")
      set_tests_properties(QtGui.NativeDataDisplayUnits PROPERTIES LABELS "qt-gui;qt-units" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtGui.NativeDisplayOptionsUnits
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtDisplayOptionsUnitTests>" "${qt_test_startup}")
      set_tests_properties(QtGui.NativeDisplayOptionsUnits PROPERTIES LABELS "qt-gui;qt-units" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtGui.NativeNumericTextUnits
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtDimensionlessInputUnitTests>" "${qt_test_startup}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/NumericTextUnitCases.json" NumericTextUnits)
      set_tests_properties(QtGui.NativeNumericTextUnits PROPERTIES LABELS "qt-gui;qt-units" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtGui.NativeNumericTextUnitsTail
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtDimensionlessInputUnitTests>" "${qt_test_startup}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/NumericTextUnitTailCases.json" NumericTextUnitsTail)
      set_tests_properties(QtGui.NativeNumericTextUnitsTail PROPERTIES LABELS "qt-gui;qt-units" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtGui.NativeNumericTextUnitsEphemerisRepair
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtDimensionlessInputUnitTests>" "${qt_test_startup}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/NumericTextEphemerisRepairCases.json" NumericTextEphemerisRepair)
      set_tests_properties(QtGui.NativeNumericTextUnitsEphemerisRepair PROPERTIES LABELS "qt-gui;qt-units" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtGui.NativeEpochUnitTransitions
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtEpochUnitTransitionTests>" "${qt_test_startup}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/EpochUnitTransitionCases.json")
      set_tests_properties(QtGui.NativeEpochUnitTransitions PROPERTIES LABELS "qt-gui;qt-units" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtGui.NativeRecordIndexUnits
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtDimensionlessInputUnitTests>" "${qt_test_startup}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/RecordIndexUnitCases.json" RecordIndexUnits)
      set_tests_properties(QtGui.NativeRecordIndexUnits PROPERTIES LABELS "qt-gui;qt-units" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtGui.NativeFunctionArgumentUnits
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtFunctionArgumentUnitTests>" "${qt_test_startup}")
      set_tests_properties(QtGui.NativeFunctionArgumentUnits PROPERTIES LABELS "qt-gui;qt-units" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtGui.NativeOrbitCameraUnits
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtOrbitCameraUnitTests>" "${qt_test_startup}")
      set_tests_properties(QtGui.NativeOrbitCameraUnits PROPERTIES LABELS "qt-gui;qt-units" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtGui.NativeNestedPhysicalUnits
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtNestedPhysicalUnitTests>" "${qt_test_startup}")
      set_tests_properties(QtGui.NativeNestedPhysicalUnits PROPERTIES LABELS "qt-gui;qt-units" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtGui.NativeCommandInputUnitsMassRepair
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtCommandUnitDisplayTests>" "${qt_test_startup}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/CommandInputUnitCases.json" "Minimize,Assignment")
      set_tests_properties(QtGui.NativeCommandInputUnitsMassRepair PROPERTIES LABELS "qt-gui;qt-units" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtGui.NativeOwnedInputUnits
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtDimensionlessInputUnitTests>" "${qt_test_startup}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/OwnedInputUnitCases.json" OwnedUnits)
      set_tests_properties(QtGui.NativeOwnedInputUnits PROPERTIES LABELS "qt-gui;qt-units" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtGui.NativeCovarianceUnitDisplay
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
         "$<TARGET_FILE:GmatQtCovarianceUnitDisplayTests>" "${qt_test_startup}")
      set_tests_properties(QtGui.NativeCovarianceUnitDisplay PROPERTIES LABELS "qt-gui;qt-units" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      foreach(dimensionless_unit_case ChemicalPrimary ElectricPrimary)
         add_test(NAME QtGui.HardwareDimensionlessUnits${dimensionless_unit_case}
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
               "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
               "$<TARGET_FILE:GmatQtNasaHardwareUnitTests>" "${qt_test_startup}"
               "${CMAKE_CURRENT_SOURCE_DIR}/tests/HardwareDimensionlessUnitCases.json" ${dimensionless_unit_case})
         set_tests_properties(QtGui.HardwareDimensionlessUnits${dimensionless_unit_case} PROPERTIES
            LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
      foreach(drag_model_case IN ITEMS Spherical SPADFile)
         add_test(NAME QtGui.NativeNasaDragModelChoice${drag_model_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaDragModelChoiceTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/DragModelChoiceCases.json" "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/DragModelChoiceOracle.py" ${drag_model_case})
         set_tests_properties(QtGui.NativeNasaDragModelChoice${drag_model_case} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
      foreach(srp_model_case IN ITEMS Spherical SPADFile NPlate)
         add_test(NAME QtGui.NativeNasaSrpModelChoice${srp_model_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaSrpModelChoiceTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/SrpModelChoiceCases.json" ${srp_model_case})
         set_tests_properties(QtGui.NativeNasaSrpModelChoice${srp_model_case} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
      foreach(force_route_case IN ITEMS CssiPicker SchattenPicker ExponentialPicker CentralBodyLuna ErrorControlNone)
         add_test(NAME QtGui.NativeNasaForceRoute${force_route_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaForceRouteTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/ForceRouteCases.json" "${CMAKE_CURRENT_SOURCE_DIR}/tests/WeatherChoiceCases.json" ${force_route_case})
         set_tests_properties(QtGui.NativeNasaForceRoute${force_route_case} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
      foreach(weather_choice_case IN ITEMS ConstantHistoryCssiPredict ConstantHistoryConstantPredict ConstantHistorySchatten00 ConstantHistorySchatten01 ConstantHistorySchatten02 ConstantHistorySchatten10 ConstantHistorySchatten11 ConstantHistorySchatten12 ConstantHistorySchatten20 ConstantHistorySchatten21 ConstantHistorySchatten22 CssiHistoryCssiPredict CssiHistoryConstantPredict CssiHistorySchatten00 CssiHistorySchatten01 CssiHistorySchatten02 CssiHistorySchatten10 CssiHistorySchatten11 CssiHistorySchatten12 CssiHistorySchatten20 CssiHistorySchatten21 CssiHistorySchatten22)
         add_test(NAME QtGui.NativeNasaWeatherChoice${weather_choice_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaWeatherChoiceTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/WeatherChoiceCases.json" ${weather_choice_case})
         set_tests_properties(QtGui.NativeNasaWeatherChoice${weather_choice_case} PROPERTIES LABELS qt-gui TIMEOUT 300 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
      foreach(force_boundary_case IN ITEMS SrpFlux NominalSun F107 F107A MagneticIndex)
         add_test(NAME QtGui.NativeNasaForceInputBoundary${force_boundary_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaForceInputBoundaryTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/ForceInputBoundaryCases.json" ${force_boundary_case})
         set_tests_properties(QtGui.NativeNasaForceInputBoundary${force_boundary_case} PROPERTIES LABELS qt-gui TIMEOUT 300 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
      foreach(user_body_all_clone_case IN ITEMS Asteroid Comet Planet Moon)
         add_test(NAME QtGui.NativeNasaUserBodyAllClone${user_body_all_clone_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaUserBodyAllCloneTests>" "${qt_test_startup}" ${user_body_all_clone_case})
         set_tests_properties(QtGui.NativeNasaUserBodyAllClone${user_body_all_clone_case} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
      foreach(user_body_clone_rename_type IN ITEMS Asteroid Comet Planet Moon)
         foreach(user_body_clone_rename_role IN ITEMS Original Clone)
            add_test(NAME QtGui.NativeNasaUserBodyCloneRename${user_body_clone_rename_type}${user_body_clone_rename_role} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
               "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaUserBodyCloneRenameTests>" "${qt_test_startup}" ${user_body_clone_rename_type} ${user_body_clone_rename_role})
            set_tests_properties(QtGui.NativeNasaUserBodyCloneRename${user_body_clone_rename_type}${user_body_clone_rename_role} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
         endforeach()
      endforeach()
      foreach(clone_policy_case Sun Mercury Venus Earth Luna Mars Jupiter Uranus Neptune Pluto Propagator SpacecraftAttitude SpacecraftVisual)
         add_test(NAME QtGui.NativeNasaClonePolicy${clone_policy_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaClonePolicyTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaClonePolicyCases.json" ${clone_policy_case})
         set_tests_properties(QtGui.NativeNasaClonePolicy${clone_policy_case} PROPERTIES LABELS qt-gui TIMEOUT 180)
      endforeach()
      foreach(command_reference_case Optimize VaryTarget VaryOptimize Target For If IfElse While Achieve Minimize Propagate Maneuver NonlinearConstraint Report Toggle Save BeginFiniteBurn EndFiniteBurn Global)
         add_test(NAME QtGui.NativeNasaCommandReference${command_reference_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaCommandReferenceTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandReferenceCases.json" ${command_reference_case})
         set_tests_properties(QtGui.NativeNasaCommandReference${command_reference_case} PROPERTIES LABELS qt-gui TIMEOUT 180)
      endforeach()
      foreach(panel_lifecycle_case SpacecraftAttitude SpacecraftVisual SpacecraftMass ImpulsiveBurn XYPlot)
         add_test(NAME QtGui.NativeNasaPanelLifecycle${panel_lifecycle_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaPanelLifecycleTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceCases.json" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaPanelMechanismCases.json" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaPanelLifecycleCases.json" ${panel_lifecycle_case})
         set_tests_properties(QtGui.NativeNasaPanelLifecycle${panel_lifecycle_case} PROPERTIES LABELS qt-gui TIMEOUT 180)
      endforeach()
      foreach(panel_exit_case ChemicalTank ChemicalThruster DifferentialCorrector)
         add_test(NAME QtGui.NativeNasaPanelLifecycle${panel_exit_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaPanelLifecycleTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceCases.json" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaExitPanelCases.json" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaExitLifecycleCases.json" ${panel_exit_case})
         set_tests_properties(QtGui.NativeNasaPanelLifecycle${panel_exit_case} PROPERTIES LABELS qt-gui TIMEOUT 180)
      endforeach()
      foreach(control_leaf_case For If IfElse While)
         add_test(NAME QtGui.NativeNasaControlLeafOrder${control_leaf_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaControlLeafOrderTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandMechanismCases.json" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaControlLeafOrderCases.json" ${control_leaf_case})
         set_tests_properties(QtGui.NativeNasaControlLeafOrder${control_leaf_case} PROPERTIES LABELS qt-gui TIMEOUT 180)
      endforeach()
      foreach(control_tree_case ForRoot ForBoundary ForInterior IfRoot IfBoundary IfInterior IfElseRoot IfElseBoundary IfElseInterior WhileRoot WhileBoundary WhileInterior)
         add_test(NAME QtGui.NativeNasaControlTree${control_tree_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaControlTreeTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandMechanismCases.json" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaControlTreeCases.json" ${control_tree_case})
         set_tests_properties(QtGui.NativeNasaControlTree${control_tree_case} PROPERTIES LABELS qt-gui TIMEOUT 180)
      endforeach()
      foreach(typed_commit_case IfVariable IfArray IfProperty IfElseVariable IfElseArray IfElseProperty WhileVariable WhileArray WhileProperty MinimizeVariable MinimizeArray MinimizeProperty PropagateVariable PropagateArray PropagateProperty NonlinearConstraintVariable NonlinearConstraintArray NonlinearConstraintProperty)
         add_test(NAME QtGui.NativeNasaTypedCommit${typed_commit_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaTypedCommitTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCommandMechanismCases.json" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaTypedCommitCases.json" ${typed_commit_case})
         set_tests_properties(QtGui.NativeNasaTypedCommit${typed_commit_case} PROPERTIES LABELS qt-gui TIMEOUT 180)
      endforeach()
   endif()
   add_test(NAME QtAcceptance.FunctionOutputScope COMMAND $<TARGET_FILE:GmatFunctionOutputScopeTests>)
   set_tests_properties(QtAcceptance.FunctionOutputScope PROPERTIES LABELS "qt-acceptance-support;gmat-core")
   add_test(NAME QtAcceptance.FunctionAutomaticOutputScope COMMAND $<TARGET_FILE:GmatFunctionAutomaticOutputScopeTests>)
   set_tests_properties(QtAcceptance.FunctionAutomaticOutputScope PROPERTIES LABELS "qt-acceptance-support;gmat-core")
   foreach(readonly_case Energy C3Energy HMAG MM OrbitPeriod VelApoapsis VelPeriapsis Angular TotalMass Elapsed)
      add_qt_test(QtGui.NasaReadonly${readonly_case} GmatQtNasaReadonlyTests "${qt_test_startup}" ${readonly_case})
   endforeach()
   foreach(frame_case Array String Spacecraft Automatic Failure NestedStop NestedPause Coordinate Defaults)
      add_qt_test(QtGui.NasaFunctionFrame${frame_case} GmatQtNasaFunctionFrameTests "${qt_test_startup}" ${frame_case})
   endforeach()
   foreach(control_case Recursion Mutual Subscribers PauseResume Stop PauseStop)
      add_qt_test(QtGui.NasaFunctionControl${control_case} GmatQtNasaFunctionControlTests "${qt_test_startup}" ${control_case})
   endforeach()
   foreach(function_case Scalar Array String Object Properties Literals NoInputs NoOutputs Nested MissingOutput)
      add_qt_test(QtGui.NasaFunctionIo${function_case} GmatQtNasaFunctionIoTests "${qt_test_startup}" ${function_case})
   endforeach()
   foreach(solar_case Earth Mars)
      add_qt_test(QtGui.NasaSolar${solar_case} GmatQtNasaSolarAxesTests "${qt_test_startup}" ${solar_case})
   endforeach()
   foreach(topo_case HorizonSphere HorizonEllipsoid Flattening Radius NorthSphere SouthSphere NorthEllipsoid SouthEllipsoid)
      add_qt_test(QtGui.NasaTopoRuntime${topo_case} GmatQtNasaTopoRuntimeTests "${qt_test_startup}" ${topo_case})
   endforeach()
   foreach(origin_case L1 L2 L3 L4 L5 SphereStatic SphereSpin EllipsoidStatic EllipsoidSpin TopoOrigins)
      add_qt_test(QtGui.NasaOriginFrame${origin_case} GmatQtNasaOriginFrameTests "${qt_test_startup}" ${origin_case})
   endforeach()
   foreach(circular_case XY XZ YX YZ ZX ZY)
      add_qt_test(QtGui.NasaCircularRV${circular_case} GmatQtNasaCircularAxesTests "${qt_test_startup}" ${circular_case})
   endforeach()
   foreach(picker_case Primary Secondary Unknown Origin)
      add_qt_test(QtGui.NasaObjectPicker${picker_case} GmatQtNasaObjectPickerTests "${qt_test_startup}" ${picker_case})
   endforeach()
   foreach(object_case RN_XY RN_XZ RN_YX RN_YZ RN_ZX RN_ZY VN_XY VN_XZ VN_YX VN_YZ VN_ZX VN_ZY OriginSpacecraft OriginBarycenter ReferenceSwap Validation)
      add_qt_test(QtGui.NasaObjectAxes${object_case} GmatQtNasaObjectAxesTests "${qt_test_startup}" ${object_case})
   endforeach()
   foreach(dynamic_case MODEq MODEc TODEq TODEc)
      add_qt_test(QtGui.NasaDynamic${dynamic_case} GmatQtNasaDynamicAxesTests "${qt_test_startup}" ${dynamic_case})
   endforeach()
   foreach(inertial_case MJ2000Eq MJ2000Ec MOEEq MOEEc TOEEq TOEEc BodyInertialCustom BodyInertialMars OriginBounds AxisSwitch)
      add_qt_test(QtGui.NasaInertial${inertial_case} GmatQtNasaInertialAxesTests "${qt_test_startup}" ${inertial_case})
   endforeach()
   foreach(lunar_case DE405 IAU2002)
      add_qt_test(QtGui.NasaLunarOrientation${lunar_case} GmatQtNasaLunarOrientationTests "${qt_test_startup}" ${lunar_case} "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaLunarOrientationCases.json")
   endforeach()
   foreach(body_spice_case SourceSwitch FramePriority PckPriority Validation LunaSource)
      add_qt_test(QtGui.NasaBodySpiceRotation${body_spice_case} GmatQtNasaBodySpiceRotationTests "${qt_test_startup}" ${body_spice_case})
   endforeach()
   foreach(body_orientation_case SpinAxisRAConstant SpinAxisRARate SpinAxisDECConstant SpinAxisDECRate RotationConstant RotationRate Coupled Epoch)
      add_qt_test(QtGui.NasaBodyOrientation${body_orientation_case} GmatQtNasaBodyOrientationTests "${qt_test_startup}" ${body_orientation_case})
   endforeach()
   foreach(body_kernel_case Defaults ListActions Validation)
      add_qt_test(QtGui.NasaBodyKernel${body_kernel_case} GmatQtNasaBodyKernelTests "${qt_test_startup}" ${body_kernel_case})
   endforeach()
   add_qt_test(QtGui.PropSetupCreation GmatQtPropSetupCreationTests "${qt_test_startup}")
   add_qt_test(QtGui.BurnOrigin GmatQtBurnOriginTests "${qt_test_startup}")
   add_qt_test(QtGui.ResourceClone GmatQtResourceCloneTests "${qt_test_startup}")
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      foreach(clone_self_case Cells X XIncluded)
         add_test(NAME QtGui.CloneSelfReference${clone_self_case}
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
               "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
               $<TARGET_FILE:GmatQtCloneSelfReferenceTests> "${qt_test_startup}" ${clone_self_case})
         set_tests_properties(QtGui.CloneSelfReference${clone_self_case} PROPERTIES
            LABELS "qt-gui;qt-resource-clone" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      endforeach()
      foreach(clone_include_case Config SplitMission Mixed BoundaryRecovery NestedMixed ArrayExpression CapturedRevision)
         add_test(NAME QtGui.NativeCloneInclude${clone_include_case}
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
               "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
               $<TARGET_FILE:GmatQtCloneIncludeTests> "${qt_test_startup}" ${clone_include_case})
         set_tests_properties(QtGui.NativeCloneInclude${clone_include_case} PROPERTIES
            LABELS "qt-gui;qt-resource-clone" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      endforeach()
   endif()
   add_qt_test(QtGui.AxisRename GmatQtAxisRenameTests "${qt_test_startup}")
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      foreach(worksheet_property RMAG SemilatusRectum)
         add_test(NAME QtGui.WorksheetOrbitAccess${worksheet_property}
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
               "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
               $<TARGET_FILE:GmatQtWorksheetOrbitAccessTests> "${qt_test_startup}" ${worksheet_property})
         set_tests_properties(QtGui.WorksheetOrbitAccess${worksheet_property} PROPERTIES
            LABELS "qt-gui;qt-orbit-parameter-access" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
         foreach(worksheet_body Sun Mercury Venus Luna Mars Jupiter Saturn Uranus Neptune Pluto
               UserMoon UserAsteroid UserComet UserPlanet)
            add_test(NAME QtAcceptance.WorksheetBody${worksheet_property}${worksheet_body}
               COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
                  "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
                  $<TARGET_FILE:GmatQtWorksheetOrbitBodyAccessTests> "${qt_test_startup}"
                  ${worksheet_property} ${worksheet_body})
            set_tests_properties(QtAcceptance.WorksheetBody${worksheet_property}${worksheet_body} PROPERTIES
               LABELS "qt-gui;qt-acceptance-support;gmat-core" TIMEOUT 60 RESOURCE_LOCK gmat_qt_engine)
         endforeach()
      endforeach()
   endif()
   foreach(anomaly_body Sun Mercury Venus Earth Luna Mars Jupiter Saturn Uranus Neptune Pluto
         UserMoon UserAsteroid UserComet UserPlanet)
      foreach(anomaly_property EA MA)
         add_qt_test(QtAcceptance.AnomalyBodyRouting${anomaly_property}${anomaly_body}
            GmatQtAnomalyBodyWriteTests "${qt_test_startup}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/AnomalyBodyRoutingCases.json"
            ${anomaly_property}${anomaly_body}CircularRouting)
         set_tests_properties(QtAcceptance.AnomalyBodyRouting${anomaly_property}${anomaly_body} PROPERTIES
            LABELS "qt-gui;qt-acceptance-support;gmat-core" TIMEOUT 60 RESOURCE_LOCK gmat_qt_engine)
      endforeach()
   endforeach()
   foreach(anomaly_boundary EAEarth MAEarth HyperMAEarth)
      add_qt_test(QtAcceptance.AnomalyWriteBoundary${anomaly_boundary} GmatQtAnomalyBodyWriteTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/AnomalyWriteBoundaryCases.json" ${anomaly_boundary})
      set_tests_properties(QtAcceptance.AnomalyWriteBoundary${anomaly_boundary} PROPERTIES
         LABELS "qt-gui;qt-acceptance-support;gmat-core" TIMEOUT 60 RESOURCE_LOCK gmat_qt_engine)
   endforeach()
   foreach(anomaly_property EA MA)
      add_qt_test(QtAcceptance.AnomalyWriteGuards${anomaly_property} GmatQtAnomalyBodyWriteTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/AnomalyBodyWriteCases.json" ${anomaly_property}Earth)
      set_tests_properties(QtAcceptance.AnomalyWriteGuards${anomaly_property} PROPERTIES
         LABELS "qt-gui;qt-acceptance-support;gmat-core" TIMEOUT 60 RESOURCE_LOCK gmat_qt_engine)
   endforeach()
   add_qt_test(QtDiagnostic.HyperbolicAnomalyFramePrecision GmatHyperbolicAnomalyFrameTests "${qt_test_startup}")
   set_tests_properties(QtDiagnostic.HyperbolicAnomalyFramePrecision PROPERTIES LABELS "qt-acceptance-support;gmat-core")
   add_qt_test(QtAcceptance.HyperbolicAnomalyFramesSigned GmatHyperbolicAnomalyFrameTests "${qt_test_startup}" --signed)
   set_tests_properties(QtAcceptance.HyperbolicAnomalyFramesSigned PROPERTIES LABELS "qt-acceptance-support;gmat-core")
   add_qt_test(QtAcceptance.HyperbolicAnomalyFramesRegular GmatHyperbolicAnomalyFrameTests "${qt_test_startup}" --ordinary)
   set_tests_properties(QtAcceptance.HyperbolicAnomalyFramesRegular PROPERTIES LABELS "qt-acceptance-support;gmat-core")
   foreach(ha_body Sun Mercury Venus Earth Luna Mars Jupiter Saturn Uranus Neptune Pluto
         UserMoon UserAsteroid UserComet UserPlanet)
      add_qt_test(QtAcceptance.HyperbolicAnomaly${ha_body} GmatQtHyperbolicAnomalyWriteTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/HyperbolicAnomalyWriteCases.json" HA${ha_body}Positive)
      set_tests_properties(QtAcceptance.HyperbolicAnomaly${ha_body} PROPERTIES
         LABELS "qt-gui;qt-acceptance-support;gmat-core" TIMEOUT 60 RESOURCE_LOCK gmat_qt_engine)
   endforeach()
   foreach(function_backend FileThrust FindEvents)
      add_qt_test(QtAcceptance.FunctionBackend${function_backend} GmatQtFunctionBackendCommandTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/FunctionBackendCommandCases.json" ${function_backend})
      set_tests_properties(QtAcceptance.FunctionBackend${function_backend} PROPERTIES
         LABELS "qt-gui;qt-acceptance-support;gmat-core" TIMEOUT 120 RESOURCE_LOCK gmat_qt_engine)
   endforeach()
   foreach(ha_case Negative Zero Unwrapped Guards DisplayMJ2000Ec DisplayBodyFixed
         QualifiedFrame QualifiedEcliptic CrossFrame)
      add_qt_test(QtAcceptance.HyperbolicAnomalyEarth${ha_case} GmatQtHyperbolicAnomalyWriteTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/HyperbolicAnomalyWriteCases.json" HAEarth${ha_case})
      set_tests_properties(QtAcceptance.HyperbolicAnomalyEarth${ha_case} PROPERTIES
         LABELS "qt-gui;qt-acceptance-support;gmat-core" TIMEOUT 60 RESOURCE_LOCK gmat_qt_engine)
   endforeach()
   foreach(ha_axes MJ2000Eq MJ2000Ec)
      add_qt_test(QtAcceptance.HyperbolicAnomalyAchieve${ha_axes} GmatQtAchieveScalarFamilyTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/HyperbolicAnomalyAchieveCases.json"
         HAFrame${ha_axes} "${CMAKE_SOURCE_DIR}")
      set_tests_properties(QtAcceptance.HyperbolicAnomalyAchieve${ha_axes} PROPERTIES
         LABELS "qt-gui;qt-acceptance-support;gmat-core" TIMEOUT 60 RESOURCE_LOCK gmat_qt_engine)
   endforeach()
   foreach(ha_extra HAMarsQualifiedFrame HAUserPlanetQualifiedFrame HAFrameFunction)
      add_qt_test(QtAcceptance.HyperbolicAnomaly${ha_extra} GmatQtHyperbolicAnomalyWriteTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/HyperbolicAnomalyWriteCases.json" ${ha_extra})
      set_tests_properties(QtAcceptance.HyperbolicAnomaly${ha_extra} PROPERTIES
         LABELS "qt-gui;qt-acceptance-support;gmat-core" TIMEOUT 60 RESOURCE_LOCK gmat_qt_engine)
   endforeach()
   foreach(achieve_scalar_key
      EllipseSMA EllipseECC EllipseINC EllipseRAAN EllipseAOP EllipseTA EllipseEA EllipseMA EllipseRadApo
      EllipseRadPer EllipseEnergy EllipseC3Energy EllipseHMAG EllipseMM EllipseOrbitPeriod EllipseVelApoapsis
      EllipseVelPeriapsis EllipseSemilatusRectum EllipseHX EllipseHY EllipseHZ EllipseRMAG EllipseRA EllipseDEC
      EllipseVMAG EllipseRAV EllipseDECV EllipseAZI EllipseFPA EllipseY EllipseZ EllipseVX EllipseVY EllipseVZ
      HyperHA HyperBdotT HyperBdotR HyperBVectorAngle HyperBVectorMag HyperOutgoingRHA HyperOutgoingDHA
      GeodeticAltitude GeodeticLatitude GeodeticLongitude GeodeticMHA GeodeticLST Euler123EulerAngle1
      Euler123EulerAngle2 Euler123EulerAngle3 Euler123EulerAngleRate1 Euler123EulerAngleRate2
      Euler123EulerAngleRate3 AttitudeDCM11 AttitudeDCM12 AttitudeDCM13 AttitudeDCM21 AttitudeDCM22
      AttitudeDCM23 AttitudeDCM31 AttitudeDCM32 AttitudeDCM33 AttitudeQ1 AttitudeQ2 AttitudeQ3 AttitudeQ4
      AttitudeMRP1 AttitudeMRP2 AttitudeMRP3 AttitudeOmegaX AttitudeOmegaY AttitudeOmegaZ BallisticCd
      BallisticCr BallisticDragArea BallisticDryMass BallisticSRPArea BallisticTotalMass TankPressure
      TankVolume TankFuelDensity TankFuelMass TankTemperature TankRefTemperature BurnElement1 BurnElement2
      BurnElement3 BurnV BurnN BurnB EpochTAI EpochTDB EpochTT EpochUTC ElapsedElapsedSecs ElapsedElapsedDays
      SolarBetaAngle
      )
      add_qt_test(QtAcceptance.AchieveScalar${achieve_scalar_key} GmatQtAchieveScalarFamilyTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/AchieveScalarFamilyCases.json"
         ${achieve_scalar_key} "${CMAKE_SOURCE_DIR}")
      set_tests_properties(QtAcceptance.AchieveScalar${achieve_scalar_key} PROPERTIES
         LABELS "qt-gui;qt-acceptance-support;gmat-core" TIMEOUT 60 RESOURCE_LOCK gmat_qt_engine)
   endforeach()
   foreach(achieve_legacy_key LegacyRLA LegacyDLA)
      add_qt_test(QtAcceptance.AchieveScalar${achieve_legacy_key} GmatQtAchieveScalarFamilyTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/AchieveScalarLegacyCases.json"
         ${achieve_legacy_key} "${CMAKE_SOURCE_DIR}")
      set_tests_properties(QtAcceptance.AchieveScalar${achieve_legacy_key} PROPERTIES
         LABELS "qt-gui;qt-acceptance-support;gmat-core" TIMEOUT 60 RESOURCE_LOCK gmat_qt_engine)
   endforeach()
   foreach(anomaly_body Sun Mercury Venus Earth Luna Mars Jupiter Saturn Uranus Neptune Pluto
         UserMoon UserAsteroid UserComet UserPlanet)
      foreach(anomaly_property EA MA)
         add_qt_test(QtAcceptance.AnomalyBodyControlled${anomaly_property}${anomaly_body}
            GmatQtAnomalyBodyWriteTests "${qt_test_startup}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/AnomalyBodyControlledCases.json" ${anomaly_property}${anomaly_body})
         set_tests_properties(QtAcceptance.AnomalyBodyControlled${anomaly_property}${anomaly_body} PROPERTIES
            LABELS "qt-gui;qt-acceptance-support;gmat-core" TIMEOUT 60 RESOURCE_LOCK gmat_qt_engine)
      endforeach()
   endforeach()
   add_qt_test(QtGui.CommandGeometry GmatQtCommandGeometryTests "${qt_test_startup}")
   add_qt_test(QtGui.ResourceRename GmatQtResourceRenameTests "${qt_test_startup}")
   add_qt_test(QtGui.FocusUndo GmatQtFocusUndoTests "${qt_test_startup}")
   add_qt_test(QtGui.ResourceVisibility GmatQtResourceVisibilityTests "${qt_test_startup}")
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      add_test(NAME QtGui.NativeStarStyles COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1 QT_SCALE_FACTOR=1
         $<TARGET_FILE:GmatQtStarStyleRenderingTests> --native)
      set_tests_properties(QtGui.NativeStarStyles PROPERTIES LABELS qt-gui TIMEOUT 60)
      add_test(NAME QtGui.NativeSensorMasks COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1 QT_SCALE_FACTOR=1
         $<TARGET_FILE:GmatQtSensorMaskRenderingTests> --native)
      set_tests_properties(QtGui.NativeSensorMasks PROPERTIES LABELS qt-gui TIMEOUT 60)
      add_test(NAME QtGui.NativeCoordinateLabels COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtCoordinateLabelTests> --native)
      set_tests_properties(QtGui.NativeCoordinateLabels PROPERTIES LABELS qt-gui TIMEOUT 60)
      add_test(NAME QtGui.NativeSegmentLabels COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtSegmentLabelTests> --native)
      set_tests_properties(QtGui.NativeSegmentLabels PROPERTIES LABELS qt-gui TIMEOUT 60)
      add_test(NAME QtGui.NativeModelDrawing COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1 QT_SCALE_FACTOR=1
         $<TARGET_FILE:GmatQtModelDrawingRenderingTests> --native)
      set_tests_properties(QtGui.NativeModelDrawing PROPERTIES LABELS qt-gui TIMEOUT 60)
      foreach(visual_transform_case Translate RotateX RotateY RotateZ Scale Compose Load3DS)
         add_test(NAME QtGui.NativeNasaVisual${visual_transform_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaVisualTransformTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaVisualTransformCases.json" ${visual_transform_case})
         set_tests_properties(QtGui.NativeNasaVisual${visual_transform_case} PROPERTIES LABELS qt-gui TIMEOUT 90)
      endforeach()
      add_test(NAME QtGui.NativePovVisualLoad COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtPovVisualTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/PovVisualCase.json" LoadPOV)
      set_tests_properties(QtGui.NativePovVisualLoad PROPERTIES LABELS qt-gui TIMEOUT 90 RESOURCE_LOCK gmat_qt_engine)
      foreach(body_texture_case Sun Mercury Venus Earth Luna Mars Jupiter Saturn Uranus Neptune Pluto Moon Asteroid Comet Planet)
         add_test(NAME QtGui.NativeNasaBodyTexture${body_texture_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaBodyTextureTests> "${qt_test_startup}" ${body_texture_case})
         set_tests_properties(QtGui.NativeNasaBodyTexture${body_texture_case} PROPERTIES LABELS qt-gui TIMEOUT 90)
      endforeach()
      foreach(vf_resource_case Forward Central ReportTruth)
         add_test(NAME QtGui.NativeNasaVF13adResource${vf_resource_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaVf13adResourceTests> "${qt_test_startup}" ${vf_resource_case})
         set_tests_properties(QtGui.NativeNasaVF13adResource${vf_resource_case} PROPERTIES LABELS qt-gui TIMEOUT 150)
      endforeach()
      foreach(integrator_controls_case RungeKutta89 RungeKutta68 RungeKutta56 PrinceDormand45 PrinceDormand78 AdamsBashforthMoulton BulirschStoer RungeKutta4 PrinceDormand853)
         add_test(NAME QtGui.NativeNasaIntegratorControls${integrator_controls_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaIntegratorControlsTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaIntegratorControlsCases.json" ${integrator_controls_case})
         set_tests_properties(QtGui.NativeNasaIntegratorControls${integrator_controls_case} PROPERTIES LABELS qt-gui TIMEOUT 180)
      endforeach()
      foreach(finite_burn_case Chemical Electric Mixed)
         add_test(NAME QtGui.NativeNasaFiniteBurnSelection${finite_burn_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaFiniteBurnSelectionTests> "${qt_test_startup}" ${finite_burn_case})
         set_tests_properties(QtGui.NativeNasaFiniteBurnSelection${finite_burn_case} PROPERTIES LABELS qt-gui TIMEOUT 150)
      endforeach()
      foreach(resource_script_case ChemicalTank ElectricTank ChemicalThruster ElectricThruster ImpulsiveBurn Barycenter XYPlot PropRungeKutta89 PropRungeKutta68 PropRungeKutta56 PropPrinceDormand45 PropPrinceDormand78 PropAdamsBashforthMoulton PropBulirschStoer PropRungeKutta4 PropPrinceDormand853 Spacecraft)
         add_test(NAME QtGui.NativeNasaResourceScript${resource_script_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaResourceScriptTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaResourceScriptCases.json" ${resource_script_case})
         set_tests_properties(QtGui.NativeNasaResourceScript${resource_script_case} PROPERTIES LABELS qt-gui TIMEOUT 150)
      endforeach()
      foreach(body_script_case Sun Mercury Venus Luna Mars Jupiter Saturn Uranus Neptune Pluto Moon Asteroid Comet Planet)
         add_test(NAME QtGui.NativeNasaBodyScript${body_script_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaBodyScriptTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaBodyScriptCases.json" ${body_script_case})
         set_tests_properties(QtGui.NativeNasaBodyScript${body_script_case} PROPERTIES LABELS qt-gui TIMEOUT 120)
      endforeach()
      add_test(NAME QtGui.NativeNasaFormationScript COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtNasaFormationScriptTests> "${qt_test_startup}")
      set_tests_properties(QtGui.NativeNasaFormationScript PROPERTIES LABELS qt-gui TIMEOUT 120)
      foreach(formation_case Membership Propagation)
         add_test(NAME QtGui.NativeNasaFormation${formation_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaFormationTests> "${qt_test_startup}" ${formation_case})
         set_tests_properties(QtGui.NativeNasaFormation${formation_case} PROPERTIES LABELS qt-gui TIMEOUT 120)
      endforeach()
      if(GMAT_QT_EXTERNAL_PLUGINS MATCHES "libVF13adOptimizer")
         foreach(vf13ad_case Initial Perturbation MaxStep Additive Multiplicative)
            add_test(NAME QtGui.NativeNasaVF13ad${vf13ad_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
               ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
               $<TARGET_FILE:GmatQtNasaVf13adVaryTests> "${qt_test_startup}" ${vf13ad_case})
            set_tests_properties(QtGui.NativeNasaVF13ad${vf13ad_case} PROPERTIES LABELS qt-gui TIMEOUT 120)
         endforeach()
         add_test(NAME QtGui.NativeNasaVF13adCreate COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaVf13adCreationTests> "${qt_test_startup}")
         set_tests_properties(QtGui.NativeNasaVF13adCreate PROPERTIES LABELS qt-gui TIMEOUT 120)
      endif()
      add_test(NAME QtGui.NativeNasaResourceNames COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtNasaResourceNameTests> "${qt_test_startup}")
      set_tests_properties(QtGui.NativeNasaResourceNames PROPERTIES LABELS qt-gui TIMEOUT 120)
      add_test(NAME QtGui.NativeNasaHelpContacts COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtNasaHelpContactTests> "${qt_test_startup}")
      set_tests_properties(QtGui.NativeNasaHelpContacts PROPERTIES LABELS qt-gui TIMEOUT 90)
      add_test(NAME QtGui.NativeNasaHelpLinks COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtNasaHelpLinkTests> "${qt_test_startup}")
      set_tests_properties(QtGui.NativeNasaHelpLinks PROPERTIES LABELS qt-gui TIMEOUT 90)
      add_test(NAME QtGui.NativeNasaScriptPreviews COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtNasaScriptPreviewTests> "${qt_test_startup}")
      set_tests_properties(QtGui.NativeNasaScriptPreviews PROPERTIES LABELS qt-gui TIMEOUT 90)
      add_test(NAME QtGui.NativeEpochPlayback COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1 QT_SCALE_FACTOR=1
         $<TARGET_FILE:GmatQtEpochPlaybackRenderingTests> --native)
      set_tests_properties(QtGui.NativeEpochPlayback PROPERTIES LABELS qt-gui TIMEOUT 60)
      add_test(NAME QtGui.NativeInterpolatedPlayback COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtInterpolatedPlaybackTests> --native)
      set_tests_properties(QtGui.NativeInterpolatedPlayback PROPERTIES LABELS qt-gui TIMEOUT 60)
      add_test(NAME QtGui.NativeWindows COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtWindowTests> "${qt_test_startup}")
      set_tests_properties(QtGui.NativeWindows PROPERTIES LABELS qt-gui TIMEOUT 60 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtGui.NativeSolverPlots COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtSolverPlotTests> "${qt_test_startup}")
      set_tests_properties(QtGui.NativeSolverPlots PROPERTIES LABELS qt-gui TIMEOUT 60 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtGui.NativeFolderRun COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtFolderRunTests> "${qt_test_startup}")
      set_tests_properties(QtGui.NativeFolderRun PROPERTIES LABELS qt-gui TIMEOUT 60 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtGui.NativeDocuments COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtScriptDocumentTests> "${qt_test_startup}")
      set_tests_properties(QtGui.NativeDocuments PROPERTIES LABELS qt-gui TIMEOUT 60 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtGui.NativeDebugger COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtDebuggerTests> "${qt_test_startup}")
      set_tests_properties(QtGui.NativeDebugger PROPERTIES LABELS qt-gui TIMEOUT 60 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtGui.NativePlots COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtPlotTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/plots.script")
      set_tests_properties(QtGui.NativePlots PROPERTIES LABELS qt-gui TIMEOUT 60 RESOURCE_LOCK gmat_qt_engine)
   endif()
   add_qt_test(QtGui.Files GmatQtFileTests)
   add_qt_test(QtGui.WhileTemplate GmatQtWhileTemplateTests "${qt_test_startup}")
   add_qt_test(QtGui.PropagationSingleStep GmatQtPropagationSingleStepTests "${qt_test_startup}")
   add_qt_test(QtGui.CameraReset GmatQtCameraResetTests "${qt_test_startup}")
   add_qt_test(QtGui.OpenFramesCameraAliases GmatQtOpenFramesCameraAliasTests)
   add_qt_test(QtGui.ResourceCreationHelp GmatQtResourceCreationHelpTests "${qt_test_startup}")
   add_qt_test(QtGui.SearchRouting GmatQtSearchRoutingTests "${qt_test_startup}")
   add_qt_test(QtGui.ReportSearchOptions GmatQtReportSearchOptionTests "${qt_test_startup}")
   add_qt_test(QtGui.ConvertedVisibility GmatQtConvertedVisibilityTests "${qt_test_startup}")
   add_qt_test(QtGui.ObjectDrawing GmatQtConvertedVisibilityTests "--controls" "${qt_test_startup}" "${PROJECT_SOURCE_DIR}/doc/DevelopersDocs/Qt6ParityValidation/converted-visibility-wayland-20261001.reference.txt")
   add_qt_test(QtGui.ObjectAxes GmatQtObjectAxesTests "${qt_test_startup}")
   add_qt_test(QtGui.ObjectGuides GmatQtObjectGuidesTests "${qt_test_startup}")
   add_qt_test(QtGui.MixedSolverScopes GmatQtMixedSolverScopeTests "${qt_test_startup}" "${CMAKE_BINARY_DIR}/qt-mixed-solver-scope")
   set_tests_properties(QtGui.MixedSolverScopes PROPERTIES TIMEOUT 60)
   if(GMAT_QT_EXTERNAL_PLUGINS MATCHES "libVF13adOptimizer")
      add_qt_test(QtGui.MixedVF13adSolverScopes GmatQtMixedSolverScopeTests "${qt_test_startup}" "${CMAKE_BINARY_DIR}/qt-mixed-vf13ad-solver-scope" "--vf13ad")
      set_tests_properties(QtGui.MixedVF13adSolverScopes PROPERTIES TIMEOUT 60)
   endif()
   add_qt_test(QtGui.TreeActivation GmatQtTreeActivationTests "${qt_test_startup}")
   set_tests_properties(QtGui.TreeActivation PROPERTIES TIMEOUT 60)
   add_qt_test(QtGui.WorkspaceReachability GmatQtWorkspaceReachabilityTests "${qt_test_startup}")
   add_qt_test(QtGui.PreviewLifetime GmatQtPreviewLifetimeTests "${qt_test_startup}")
   add_qt_test(QtGui.ObjectVelocity GmatQtObjectVelocityTests "${qt_test_startup}")
   add_qt_test(QtGui.MissionLabelsWrite GmatQtMissionLabelWriteTests "${qt_test_startup}")
   add_qt_test(QtGui.FontMetadata GmatQtConvertedVisibilityTests "--font-metadata")
   add_qt_test(QtGui.FontRendering GmatQtConvertedVisibilityTests "--font-render")
   add_qt_test(QtGui.ConvertedFonts GmatQtConvertedVisibilityTests "--fonts" "${qt_test_startup}" "${PROJECT_SOURCE_DIR}/doc/DevelopersDocs/Qt6ParityValidation/converted-visibility-wayland-20261001.reference.txt")
   add_qt_test(QtGui.WidthRendering GmatQtConvertedVisibilityTests "--width-render")
   add_qt_test(QtGui.ConvertedWidths GmatQtConvertedVisibilityTests "--widths" "${qt_test_startup}" "${PROJECT_SOURCE_DIR}/doc/DevelopersDocs/Qt6ParityValidation/converted-visibility-wayland-20261001.reference.txt")
   add_qt_test(QtGui.MarkerMetadata GmatQtConvertedVisibilityTests "--marker-metadata")
   add_qt_test(QtGui.ConvertedMarkers GmatQtConvertedVisibilityTests "--markers" "${qt_test_startup}" "${PROJECT_SOURCE_DIR}/doc/DevelopersDocs/Qt6ParityValidation/converted-visibility-wayland-20261001.reference.txt")
   add_qt_test(QtGui.ObjectDrawingLayout GmatQtConvertedVisibilityTests "--drawing-layout")
   add_qt_test(QtGui.OrbitDataAvailability GmatQtOrbitDataAvailabilityTests "${qt_test_startup}")
   set_tests_properties(QtGui.OrbitDataAvailability PROPERTIES TIMEOUT 60)
   add_qt_test(QtGui.ReceiverErrorModels GmatQtReceiverErrorModelTests "${qt_test_startup}")
   add_qt_test(QtGui.TransmitterSolveFors GmatQtTransmitterSolveForTests "${qt_test_startup}")
   add_qt_test(QtGui.ModelDrawingBackend GmatQtModelDrawingBackendTests "${qt_test_startup}")
   add_qt_test(QtGui.ModelDrawingEditor GmatQtModelDrawingEditorTests "${qt_test_startup}")
   add_qt_test(QtGui.ModelDrawingRuntime GmatQtModelDrawingRuntimeTests "${qt_test_startup}")
   add_qt_test(QtGui.PlaybackOptionsBackend GmatQtPlaybackOptionsBackendTests "${qt_test_startup}")
   add_qt_test(QtGui.PlaybackOptionsEditor GmatQtPlaybackOptionsEditorTests "${qt_test_startup}")
   add_qt_test(QtGui.PlaybackOptionsRuntime GmatQtPlaybackOptionsRuntimeTests "${qt_test_startup}")
   add_qt_test(QtGui.SimulationClock GmatQtSimulationClockTests)
   add_qt_test(QtGui.EpochPlaybackRendering GmatQtEpochPlaybackRenderingTests)
   add_qt_test(QtGui.ClockArcCapture GmatQtClockArcCaptureTests "${qt_test_startup}")
   add_qt_test(QtGui.EpochPlayback GmatQtEpochPlaybackTests)
   add_qt_test(QtGui.StarOptionsBackend GmatQtStarOptionsBackendTests "${qt_test_startup}")
   add_qt_test(QtGui.StarOptionsEditor GmatQtStarOptionsEditorTests "${qt_test_startup}")
   add_qt_test(QtGui.StarStyleRendering GmatQtStarStyleRenderingTests)
   set_tests_properties(QtGui.StarStyleRendering PROPERTIES ENVIRONMENT "QT_SCALE_FACTOR=1")
   add_test(NAME QtAcceptance.SolarCoefficientUnits COMMAND GmatQtSolarCoefficientUnitTests)
   set_tests_properties(QtAcceptance.SolarCoefficientUnits PROPERTIES LABELS qt-acceptance-support TIMEOUT 30)
   add_test(NAME QtAcceptance.MessageWindowMetadata COMMAND GmatQtMessageWindowMetadataTests)
   set_tests_properties(QtAcceptance.MessageWindowMetadata PROPERTIES LABELS qt-acceptance-support TIMEOUT 30)
   add_test(NAME QtAcceptance.InputDocumentationResolver
      COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/InputDocumentationResolverTests.py")
   set_tests_properties(QtAcceptance.InputDocumentationResolver PROPERTIES LABELS qt-acceptance-support TIMEOUT 30)
   add_test(NAME QtAcceptance.DocumentationTextEdits
      COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/DocumentationTextEditsTests.py")
   set_tests_properties(QtAcceptance.DocumentationTextEdits PROPERTIES LABELS qt-acceptance-support TIMEOUT 30)
   add_test(NAME QtAcceptance.InputConstructionInventory
      COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/InputConstructionInventoryTests.py")
   set_tests_properties(QtAcceptance.InputConstructionInventory PROPERTIES LABELS qt-acceptance-support TIMEOUT 30)
   add_qt_test(QtGui.PlotCaptionLifecycle GmatQtPlotCaptionLifecycleTests "${qt_test_startup}")
   set_tests_properties(QtGui.PlotCaptionLifecycle PROPERTIES LABELS "qt-gui;qt-acceptance-support;qt-acceptance-transaction")
   add_qt_test(QtGui.SensorMaskUnits GmatQtSensorMaskUnitTests "${qt_test_startup}")
   set_tests_properties(QtGui.SensorMaskUnits PROPERTIES LABELS "qt-gui;qt-acceptance-support;qt-acceptance-transaction")
   add_qt_test(QtGui.SensorMaskBackend GmatQtSensorMaskBackendTests "${qt_test_startup}")
   add_qt_test(QtGui.SensorMaskEditor GmatQtSensorMaskEditorTests "${qt_test_startup}")
   add_qt_test(QtGui.SensorMaskRendering GmatQtSensorMaskRenderingTests)
   set_tests_properties(QtGui.SensorMaskRendering PROPERTIES ENVIRONMENT "QT_SCALE_FACTOR=1")
   add_qt_test(QtGui.LastNSolver GmatQtLastNSolverTests "${qt_test_startup}")
   add_qt_test(QtGui.CoordinateLabels GmatQtCoordinateLabelTests "${qt_test_startup}")
   add_qt_test(QtGui.SegmentLabels GmatQtSegmentLabelTests "${qt_test_startup}")
   add_qt_test(QtGui.SegmentArc GmatQtSegmentArcTests "${qt_test_startup}" "${CMAKE_BINARY_DIR}/qt-segment-arc")
   set_tests_properties(QtGui.SegmentArc PROPERTIES TIMEOUT 60)
   add_qt_test(QtGui.SegmentCameras GmatQtSegmentCameraTests "${qt_test_startup}")
   add_qt_test(QtGui.OpenFramesSyntax GmatQtSegmentCameraTests "${qt_test_startup}" --syntax)
   add_qt_test(QtGui.UnplottedBodyCameras GmatQtUnplottedBodyCameraTests "${qt_test_startup}")
   add_qt_test(QtGui.OpenFramesVectors GmatQtOpenFramesVectorTests "${qt_test_startup}")
   add_qt_test(QtGui.StringArrayDispatch GmatQtStringArrayDispatchTests "${qt_test_startup}")
   add_qt_test(QtGui.Workflow GmatQtWorkflowTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/propagate.script")
   add_qt_test(QtGui.Mission GmatQtMissionTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/mission.script")
   add_qt_test(QtGui.MissionInsertion GmatQtMissionTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/mission.script" --insertion)
   add_qt_test(QtGui.Compatibility GmatQtCompatibilityTests "${qt_test_startup}" "${PROJECT_SOURCE_DIR}/application/samples")
   add_test(NAME QtGui.NasaCommandPrepareRestrictionsOriginal COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
      "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaCommandPrepareRestrictionTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/command-operation-dispositions/PrepareMissionSequence.json" PrepareMissionSequence Original)
   set_tests_properties(QtGui.NasaCommandPrepareRestrictionsOriginal PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   add_test(NAME QtGui.NasaCommandPrepareProtectedOperationsOriginal COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
      "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaCommandPrepareProtectedOperationTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/command-operation-dispositions/PrepareMissionSequence.json" PrepareMissionSequence Original)
   set_tests_properties(QtGui.NasaCommandPrepareProtectedOperationsOriginal PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   add_test(NAME QtGui.NasaCommandPrepareOperationsOriginal COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
      "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaCommandPrepareOperationTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/command-operation-dispositions/PrepareMissionSequence.json" PrepareMissionSequence Original)
   set_tests_properties(QtGui.NasaCommandPrepareOperationsOriginal PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   add_test(NAME QtGui.NasaCommandHiddenDispositions COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
      "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaCommandHiddenDispositionTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/command-operation-dispositions")
   set_tests_properties(QtGui.NasaCommandHiddenDispositions PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   foreach(structural_operation EndFor EndIf EndWhile EndTarget EndOptimize Else BeginMissionSequence)
      foreach(structural_position Original OuterIf)
         if(structural_operation STREQUAL "BeginMissionSequence" AND structural_position STREQUAL "OuterIf")
            continue()
         endif()
         add_test(NAME QtGui.NasaCommandStructuralOperations${structural_operation}${structural_position} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaCommandStructuralOperationTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/command-operation-structural/${structural_operation}.json" ${structural_operation} ${structural_position})
         set_tests_properties(QtGui.NasaCommandStructuralOperations${structural_operation}${structural_position} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
   endforeach()
   foreach(optimizer_end_position Original OuterIf)
      add_test(NAME QtGui.OptimizeWorksheetEndTarget${optimizer_end_position} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaCommandStructuralOperationTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/command-operation-structural/OptimizeEndTarget.json" EndTarget ${optimizer_end_position})
      set_tests_properties(QtGui.OptimizeWorksheetEndTarget${optimizer_end_position} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(alias_operation AssignmentAliases ScriptEvent)
      foreach(alias_position Original OuterIf)
         add_test(NAME QtGui.NasaCommandAliasOperations${alias_operation}${alias_position} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaCommandAliasOperationTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/command-operation-aliases/${alias_operation}.json" ${alias_operation} ${alias_position})
         set_tests_properties(QtGui.NasaCommandAliasOperations${alias_operation}${alias_position} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
   endforeach()
   foreach(solver_parent_operation Achieve VaryTarget VaryOptimize Minimize NonlinearConstraint)
      add_test(NAME QtGui.NasaCommandControlOperations${solver_parent_operation}SolverOuterIf COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaCommandSolverParentOperationTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/command-operation-control/${solver_parent_operation}.json" ${solver_parent_operation} SolverOuterIf)
      set_tests_properties(QtGui.NasaCommandControlOperations${solver_parent_operation}SolverOuterIf PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(control_operation Propagate Maneuver BeginFiniteBurn EndFiniteBurn For If IfElse While Target Achieve VaryTarget Optimize VaryOptimize Minimize NonlinearConstraint Assignment Stop)
      foreach(control_position Original OuterIf)
         add_test(NAME QtGui.NasaCommandControlOperations${control_operation}${control_position} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaCommandControlOperationTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/command-operation-control/${control_operation}.json" ${control_operation} ${control_position})
         set_tests_properties(QtGui.NasaCommandControlOperations${control_operation}${control_position} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
   endforeach()
   foreach(summary_family VaryTarget VaryOptimize)
      add_test(NAME QtGui.SolverControlSummary${summary_family}
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
         "$<TARGET_FILE:GmatQtNasaSolverControlSummaryTests>" "${qt_test_startup}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/command-operation-control/${summary_family}.json" ${summary_family} OuterIf)
      set_tests_properties(QtGui.SolverControlSummary${summary_family} PROPERTIES
         LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(output_operation ClearPlot PenUp PenDown MarkPoint Write Global Report Save Toggle SaveMission CommandEchoOn CommandEchoOff)
      foreach(output_position Root Branch)
         add_test(NAME QtGui.NasaCommandOutputOperations${output_operation}${output_position} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaCommandOutputOperationTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/command-operation-output/${output_operation}.json" ${output_operation} ${output_position})
         set_tests_properties(QtGui.NasaCommandOutputOperations${output_operation}${output_position} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
   endforeach()
   foreach(backend_operation RunSimulator RunEstimator RunSmoother)
      foreach(backend_position Root Branch)
         add_test(NAME QtGui.NasaCommandNavigationOperations${backend_operation}${backend_position} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaCommandNavigationOperationTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/command-operation-navigation/${backend_operation}.json" ${backend_operation} ${backend_position})
         set_tests_properties(QtGui.NasaCommandNavigationOperations${backend_operation}${backend_position} PROPERTIES LABELS qt-gui TIMEOUT 300 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
   endforeach()
   foreach(backend_operation Set BeginFileThrust EndFileThrust FindEvents)
      foreach(backend_position Root Branch)
         add_test(NAME QtGui.NasaCommandBackendOperations${backend_operation}${backend_position} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaCommandBackendOperationTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/command-operation-backends/${backend_operation}.json" ${backend_operation} ${backend_position})
         set_tests_properties(QtGui.NasaCommandBackendOperations${backend_operation}${backend_position} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
   endforeach()
   foreach(operation_family CallGmatFunction CallPythonFunction CallBuiltinGmatFunction UpdateDynamicData)
      foreach(operation_position Root Branch)
         add_test(NAME QtGui.NasaCommandOperations${operation_family}${operation_position} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaCommandOperationExtensionTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/script-event-commands/${operation_family}.json" ${operation_family} ${operation_position})
         set_tests_properties(QtGui.NasaCommandOperations${operation_family}${operation_position} PROPERTIES LABELS qt-gui TIMEOUT 120 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
   endforeach()
   foreach(matlab_operation_position Root Branch)
      add_test(NAME QtGui.NativeMatlabCommandOperations${matlab_operation_position}
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunMatlabCommandOperation.py"
         "$<TARGET_FILE:GmatQtMatlabCommandOperationTests>" "${qt_test_startup}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/MatlabCommandOperationCase.json" ${matlab_operation_position})
      set_tests_properties(QtGui.NativeMatlabCommandOperations${matlab_operation_position} PROPERTIES
         LABELS "qt-acceptance-support;qt-gui" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      if(NOT TARGET MatlabInterface)
         set_tests_properties(QtGui.NativeMatlabCommandOperations${matlab_operation_position} PROPERTIES DISABLED TRUE)
      endif()
   endforeach()
   foreach(creation_family Optimize Target If While For BeginFiniteBurn EndFiniteBurn Maneuver
      Assignment Toggle PenUp PenDown Propagate Report Save ScriptEvent RunSimulator RunEstimator
      CallGmatFunction CallMatlabFunction Stop)
      foreach(creation_context For While Target Optimize)
         add_test(NAME QtGui.NativeCreationPosition${creation_family}${creation_context}
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtMissionCreationPositionTests>" "${qt_test_startup}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/MissionCreationPositionCases.json" ${creation_family}${creation_context})
         set_tests_properties(QtGui.NativeCreationPosition${creation_family}${creation_context} PROPERTIES
            LABELS "qt-acceptance-support;qt-gui" TIMEOUT 240 RESOURCE_LOCK gmat_qt_engine)
      endforeach()
      add_test(NAME QtGui.NativeCreationElseBoundary${creation_family}
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
         "$<TARGET_FILE:GmatQtMissionCreationPositionTests>" "${qt_test_startup}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/MissionCreationElseBoundaryCases.json" ${creation_family}IfElse)
      set_tests_properties(QtGui.NativeCreationElseBoundary${creation_family} PROPERTIES
         LABELS "qt-acceptance-support;qt-gui" TIMEOUT 240 RESOURCE_LOCK gmat_qt_engine)
   endforeach()
   foreach(formation_clone_mode Exclusive Shared)
      add_test(NAME QtGui.NativeFormationClone${formation_clone_mode}
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
         "$<TARGET_FILE:GmatQtFormationCloneScopeTests>" "${qt_test_startup}" ${formation_clone_mode})
      set_tests_properties(QtGui.NativeFormationClone${formation_clone_mode} PROPERTIES
         LABELS "qt-acceptance-support;qt-gui" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
   endforeach()
   foreach(iau_body Sun Mercury Venus Mars Jupiter Saturn Uranus Neptune Pluto)
      add_test(NAME QtGui.NasaDefaultOrientation${iau_body} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaDefaultBodyOrientationTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaDefaultBodyOrientationCases.json" ${iau_body})
      set_tests_properties(QtGui.NasaDefaultOrientation${iau_body} PROPERTIES LABELS qt-gui TIMEOUT 120 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   add_test(NAME QtAcceptance.EopDailyKnot COMMAND GmatEopDailyKnotTests "${PROJECT_SOURCE_DIR}/application/data/time/tai-utc.dat")
   set_tests_properties(QtAcceptance.EopDailyKnot PROPERTIES LABELS "qt-support;time" TIMEOUT 30)
   add_test(NAME QtGui.NasaEarthFk5Orientation COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
      "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaEarthFk5Tests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaEarthFk5Cases.json")
   set_tests_properties(QtGui.NasaEarthFk5Orientation PROPERTIES LABELS qt-gui TIMEOUT 120 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   if(TARGET GmatQtNasaMsise86Tests)
      add_test(NAME QtGui.NasaMsise86Domain COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaMsise86BoundaryTests>" "${qt_test_startup}")
      set_tests_properties(QtGui.NasaMsise86Domain PROPERTIES LABELS qt-gui TIMEOUT 120 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      foreach(msis_case Baseline SolarFlux AverageFlux MagneticIndex LowAltitude HighAltitude South NearPole Equator Date Longitude Oblate)
         add_test(NAME QtGui.NasaMsise86${msis_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaMsise86Tests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaMsise86Cases.json" ${msis_case})
         set_tests_properties(QtGui.NasaMsise86${msis_case} PROPERTIES LABELS qt-gui TIMEOUT 120 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
   endif()
   add_qt_test(QtGui.Atmosphere GmatQtAtmosphereTests "${qt_test_startup}")
   add_qt_test(QtGui.MarsGramControls GmatQtMarsGramControlsTests "${qt_test_startup}")
   add_qt_test(QtGui.ForceSource GmatQtForceSourceTests "${qt_test_startup}")
   add_qt_test(QtGui.ForceSelectors GmatQtForceSelectorTests "${qt_test_startup}")
   add_qt_test(QtGui.GravityBodies GmatQtGravityBodyTests "${qt_test_startup}")
   add_qt_test(QtGui.MarsGravity GmatQtMarsGravityTests "${qt_test_startup}")
   add_qt_test(QtGui.ImplicitGravity GmatQtImplicitGravityTests "${qt_test_startup}")
   add_qt_test(QtGui.Stations GmatQtStationTests "${qt_test_startup}")
   add_qt_test(QtGui.CustomFovControls GmatQtCustomFovControlsTests "${qt_test_startup}")
   add_qt_test(QtGui.CustomFovPaths GmatQtCustomFovPathsTests "${qt_test_startup}")
   add_qt_test(QtGui.Region GmatQtRegionTests "${qt_test_startup}")
   foreach(eclipse_result_case Mixed Umbra Penumbra AllTypes Antumbra NoEvents Alternate WriteOff Bounded)
      add_qt_test(QtGui.NasaEclipseResult${eclipse_result_case} GmatQtNasaEclipseResultTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaEclipseResultCases.json" ${eclipse_result_case})
   endforeach()
   foreach(eclipse_light_time_case AllTypes Antumbra StellarIgnored)
      add_qt_test(QtGui.NasaEclipseLightTime${eclipse_light_time_case} GmatQtNasaEclipseLightTimeTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaEclipseLightTimeCases.json" ${eclipse_light_time_case})
   endforeach()
   foreach(contact_occultation_case None Luna Mars Both)
      add_qt_test(QtGui.NasaContactOccultation${contact_occultation_case} GmatQtNasaContactOccultationTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaContactOccultationCases.json" ${contact_occultation_case})
   endforeach()
   foreach(contact_result_case MultiStation SingleStation Bounded)
      add_qt_test(QtGui.NasaContactResult${contact_result_case} GmatQtNasaContactResultTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaContactResultCases.json" ${contact_result_case})
   endforeach()
   foreach(multi_target_case PairRise TripletBoth ReverseSet SingletonOther BoundedMixed PairIntervals PairMixed DarkOnly)
      add_qt_test(QtGui.NasaMultiTargetContact${multi_target_case} GmatQtNasaMultiTargetContactTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaMultiTargetContactCases.json" ${multi_target_case})
   endforeach()
   foreach(station_event_case RiseOnly SetOnly Both MixedRise MixedSet MixedBoth BoundedBoth BoundedMixed DarkOnly OtherTarget)
      add_qt_test(QtGui.NasaStationEvent${station_event_case} GmatQtNasaContactResultTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaStationEventCases.json" ${station_event_case})
   endforeach()
   add_qt_test(QtGui.EventLocators GmatQtEventLocatorTests "${qt_test_startup}")
   add_qt_test(QtGui.EventLocatorCreation GmatQtEventLocatorCreationTests "${qt_test_startup}")
   add_qt_test(QtGui.OwnedPlotBatch GmatQtOwnedPlotBatchTests "${qt_test_startup}")
   add_qt_test(QtGui.BulirschControls GmatQtBulirschControlsTests "${qt_test_startup}")
   add_qt_test(QtGui.Thrusters GmatQtThrusterTests "${qt_test_startup}")
   add_qt_test(QtGui.Burns GmatQtBurnTests "${qt_test_startup}")
   add_qt_test(QtGui.NasaInterpolatorOrder GmatQtNasaInterpolatorOrderTests)
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      foreach(filter_format_case FilterOem FilterSpk FilterCode500 FilterStk SmootherOem SmootherSpk SmootherCode500 SmootherStk)
         add_test(NAME QtGui.NativeNasaFilterFormat${filter_format_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaFilterFormatTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFilterFormatCases.json" ${filter_format_case})
         set_tests_properties(QtGui.NativeNasaFilterFormat${filter_format_case} PROPERTIES LABELS qt-gui TIMEOUT 180)
      endforeach()
      foreach(batch_spk_case Positive Negative)
         add_test(NAME QtGui.NativeNasaBatchSpk${batch_spk_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaBatchSpkTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaBatchSpkCases.json" ${batch_spk_case}
            "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/BatchSpkOracle.py")
         set_tests_properties(QtGui.NativeNasaBatchSpk${batch_spk_case} PROPERTIES LABELS qt-gui TIMEOUT 180)
      endforeach()
      foreach(batch_format_case StkKilometers StkMeters Code500Little Code500Big)
         add_test(NAME QtGui.NativeNasaBatchFormat${batch_format_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaBatchFormatTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaBatchFormatCases.json" ${batch_format_case}
            "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/BatchFormatOracle.py")
         set_tests_properties(QtGui.NativeNasaBatchFormat${batch_format_case} PROPERTIES LABELS qt-gui TIMEOUT 180)
      endforeach()
      foreach(batch_mode_case InitialGuess IterationLimit Reentry)
         set(batch_mode_fixture "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaBatchEphemerisCases.json")
         if(batch_mode_case STREQUAL "IterationLimit")
            set(batch_mode_fixture "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaBatchIterationCases.json")
         endif()
         add_test(NAME QtGui.NativeNasaBatchMode${batch_mode_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaBatchModeTests> "${qt_test_startup}" "${batch_mode_fixture}" ${batch_mode_case})
         set_tests_properties(QtGui.NativeNasaBatchMode${batch_mode_case} PROPERTIES LABELS qt-gui TIMEOUT 180)
      endforeach()
   endif()
   foreach(batch_ephemeris_case Positive Negative)
      add_qt_test(QtGui.NasaBatchEphemeris${batch_ephemeris_case} GmatQtNasaBatchEphemerisTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaBatchEphemerisCases.json" ${batch_ephemeris_case})
      set_tests_properties(QtGui.NasaBatchEphemeris${batch_ephemeris_case} PROPERTIES TIMEOUT 180)
   endforeach()
   foreach(nested_batch TargetDC OptimizeYukon OptimizeVF13ad)
      add_test(NAME QtGui.NasaNestedBatch${nested_batch} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaNestedBatchTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/nested-batch/${nested_batch}.json" ${nested_batch})
      set_tests_properties(QtGui.NasaNestedBatch${nested_batch} PROPERTIES LABELS qt-gui TIMEOUT 600 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   add_test(NAME QtGui.NasaFunctionNavigationScope COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
      "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionNavigationScopeTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/script-event-backends/Navigation.json")
   set_tests_properties(QtGui.NasaFunctionNavigationScope PROPERTIES LABELS qt-gui TIMEOUT 300 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   add_test(NAME QtGui.NasaFunctionResourceCensus COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
      "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionResourceCensusTests>" "${qt_test_startup}")
   set_tests_properties(QtGui.NasaFunctionResourceCensus PROPERTIES LABELS qt-gui TIMEOUT 90 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   add_test(NAME QtGui.NasaFunctionParameterRoles COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
      "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionParameterRolesTests>" "${qt_test_startup}")
   set_tests_properties(QtGui.NasaFunctionParameterRoles PROPERTIES LABELS qt-gui TIMEOUT 90 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   add_test(NAME QtGui.NasaFunctionVectorResource COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
      "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionVectorResourceTests>" "${qt_test_startup}")
   set_tests_properties(QtGui.NasaFunctionVectorResource PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   add_test(NAME QtGui.NasaFunctionGlobalArray COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
      "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionGlobalArrayTests>" "${qt_test_startup}")
   set_tests_properties(QtGui.NasaFunctionGlobalArray PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   add_test(NAME QtGui.NasaFunctionResourceMetadata COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
      "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionResourceMetadataTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionRemainingResourceCases.json")
   set_tests_properties(QtGui.NasaFunctionResourceMetadata PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   add_test(NAME QtAcceptance.FunctionResourceCopy COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
      "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatFunctionResourceCopyTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionRemainingResourceCases.json")
   set_tests_properties(QtAcceptance.FunctionResourceCopy PROPERTIES LABELS "qt-acceptance-support;gmat-core" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   add_executable(GmatNativeValueProviderTests tests/NativeValueProviderTests.cpp)
   target_link_libraries(GmatNativeValueProviderTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatNativeValueProviderTests GmatQt)
   add_test(NAME QtAcceptance.NativeValueProviders COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
      "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatNativeValueProviderTests>" "${qt_test_startup}")
   set_tests_properties(QtAcceptance.NativeValueProviders PROPERTIES LABELS "qt-acceptance-support;gmat-core" TIMEOUT 90 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   add_executable(GmatOemWireOrderTests tests/OemWireOrderTests.cpp)
   target_link_libraries(GmatOemWireOrderTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatOemWireOrderTests GmatQt)
   add_test(NAME QtAcceptance.OemWireOrder COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
      "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatOemWireOrderTests>" "${qt_test_startup}")
   set_tests_properties(QtAcceptance.OemWireOrder PROPERTIES LABELS "qt-acceptance-support;gmat-core" TIMEOUT 90 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   add_test(NAME QtAcceptance.AttitudeResourceCopy COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
      "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatAttitudeResourceCopyTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionAttitudeResourceCases.json")
   set_tests_properties(QtAcceptance.AttitudeResourceCopy PROPERTIES LABELS "qt-acceptance-support;gmat-core" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   add_test(NAME QtAcceptance.MathNodeClone COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
      "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatMathNodeCloneTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaMathNodeCloneCases.json")
   set_tests_properties(QtAcceptance.MathNodeClone PROPERTIES LABELS "qt-acceptance-support;gmat-core" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   add_test(NAME QtAcceptance.MathResourceCopy COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
      "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatMathResourceCopyTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionMathResourceCases.json")
   set_tests_properties(QtAcceptance.MathResourceCopy PROPERTIES LABELS "qt-acceptance-support;gmat-core" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   foreach(function_math_resource MathElement Add Divide Multiply Negate Subtract Abs Ceil Exp Fix Floor Log Log10 Min Mod Power Sqrt Cross Det Diag Inv Norm Rand Randn Transpose Sin Cos Tan Asin Acos Atan Atan2 DegToRad RadToDeg Deg2Rad Rad2Deg Sprintf Strcat Strcmp Strfind Strrep Substr Strlen FunctionRunner)
      add_test(NAME QtGui.NasaFunctionMathResource${function_math_resource} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionMathResourceTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionMathResourceCases.json" ${function_math_resource})
      set_tests_properties(QtGui.NasaFunctionMathResource${function_math_resource} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   add_test(NAME QtAcceptance.GetLastStateBinding COMMAND "$<TARGET_FILE:GmatGetLastStateBindingTests>" "${qt_test_startup}")
   set_tests_properties(QtAcceptance.GetLastStateBinding PROPERTIES LABELS "qt-acceptance-support;gmat-core" TIMEOUT 60 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   foreach(function_builtin_scope Angle GetLastState GetEphemStates)
      add_test(NAME QtGui.NasaFunctionBuiltinScope${function_builtin_scope} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionBuiltinScopeTests>" "${qt_test_startup}" "${CMAKE_CURRENT_BINARY_DIR}/NasaFunctionBuiltinScopeCases.json" ${function_builtin_scope})
      set_tests_properties(QtGui.NasaFunctionBuiltinScope${function_builtin_scope} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(function_builtin_auto Angle GetLastState GetEphemStates QuaternionProduct QuaternionRotation QuaternionDCM Sign SignAlias StringNumber StringNumberAlias NumberString NumberStringAlias TimeConversion SystemClock RandomSeed TimedPause TimedPauseAlias FixedRotation)
      add_test(NAME QtGui.NasaFunctionBuiltinAutomaticGlobal${function_builtin_auto} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionBuiltinAutomaticGlobalTests>" "${qt_test_startup}" "${CMAKE_CURRENT_BINARY_DIR}/NasaFunctionBuiltinAutomaticGlobalCases.json" ${function_builtin_auto})
      set_tests_properties(QtGui.NasaFunctionBuiltinAutomaticGlobal${function_builtin_auto} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   add_test(NAME QtGui.NasaFunctionAutoResourceGmatFunction COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
      "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionAutomaticGmatHelperTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionAutomaticGmatHelperCases.json" GmatFunction)
   set_tests_properties(QtGui.NasaFunctionAutoResourceGmatFunction PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   foreach(function_auto_reference Barycenter LibrationPoint)
      add_test(NAME QtGui.NasaFunctionAutoResource${function_auto_reference} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionAutomaticReferenceTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionAutomaticReferenceCases.json" ${function_auto_reference})
      set_tests_properties(QtGui.NasaFunctionAutoResource${function_auto_reference} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(function_body Star Planet Moon Comet Asteroid Sun)
      add_test(NAME QtGui.NasaFunctionBody${function_body} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionBodyTests>" "${qt_test_startup}" "${CMAKE_CURRENT_BINARY_DIR}/NasaFunctionBodyCases.json" ${function_body})
      set_tests_properties(QtGui.NasaFunctionBody${function_body} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   set_tests_properties(QtGui.NasaFunctionBodyStar PROPERTIES LABELS "qt-gui;qt-gui-custom-star-probe")
   foreach(function_owned PropSetup CoordinateSystem PropSetupStoppedTime)
      add_test(NAME QtGui.NasaFunctionOwned${function_owned} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionOwnedScopeTests>" "${qt_test_startup}" ${function_owned})
      set_tests_properties(QtGui.NasaFunctionOwned${function_owned} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   set_tests_properties(QtGui.NasaFunctionOwnedPropSetup PROPERTIES LABELS "qt-gui;qt-gui-strict-stop-time-probe")
   foreach(function_owned_type TOEEq TOEEc MOEEq MOEEc TODEq TODEc MODEq MODEc ObjectReferenced Equator BodyFixed BodyInertial GSE GSM Topocentric LocalAlignedConstrained SPICE ICRF BodySpinSun TEME PrinceDormand45 RungeKutta68 RungeKutta56 AdamsBashforthMoulton SPK Code500 STK CCSDS-OEM RungeKutta4 BulirschStoer PrinceDormand853 SPICESGP4)
      add_test(NAME QtGui.NasaFunctionOwnedType${function_owned_type} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionOwnedTypeTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionOwnedTypeCases.json" ${function_owned_type})
      set_tests_properties(QtGui.NasaFunctionOwnedType${function_owned_type} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(clock_profile FromSpacecraft EphemStart ScriptStart RealScriptStart)
      foreach(clock_format Code500 STK CCSDS-OEM)
         add_test(NAME QtGui.NasaFunctionEphemerisClock${clock_format}${clock_profile} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionOwnedTypeTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionEphemerisClock${clock_profile}Cases.json" ${clock_format})
         set_tests_properties(QtGui.NasaFunctionEphemerisClock${clock_format}${clock_profile} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
   endforeach()
   foreach(fraction_profile FractionLittle FractionBig)
      add_test(NAME QtGui.NasaFunctionEphemerisClockCode500${fraction_profile} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionOwnedTypeTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionEphemerisClock${fraction_profile}Cases.json" Code500)
      set_tests_properties(QtGui.NasaFunctionEphemerisClockCode500${fraction_profile} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   if(TARGET GmatCode500EpochInterpolationTests)
      add_test(NAME QtAcceptance.Code500EpochInterpolation COMMAND "${Python3_EXECUTABLE}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunCode500EpochInterpolation.py"
         "$<TARGET_FILE:GmatCode500EpochInterpolationTests>" "${qt_test_startup}")
      set_tests_properties(QtAcceptance.Code500EpochInterpolation PROPERTIES LABELS "qt-acceptance-support;gmat-core"
         TIMEOUT 90 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endif()
   add_test(NAME QtAcceptance.TextEphemerisEpoch COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunTextEphemerisEpoch.py"
      "$<TARGET_FILE:GmatTextEphemerisEpochTests>" "${qt_test_startup}")
   set_tests_properties(QtAcceptance.TextEphemerisEpoch PROPERTIES LABELS "qt-acceptance-support;gmat-core"
      TIMEOUT 90 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   add_test(NAME QtAcceptance.OemWriterRecordSupport COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunOemWriterRecordSupport.py"
      "$<TARGET_FILE:GmatOemWriterRecordSupportTests>" "${qt_test_startup}")
   set_tests_properties(QtAcceptance.OemWriterRecordSupport PROPERTIES LABELS "qt-acceptance-support;gmat-core"
      TIMEOUT 90 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   foreach(clock_profile UTC Denver Kolkata)
      if(clock_profile STREQUAL "UTC")
         set(clock_zone "UTC")
      elseif(clock_profile STREQUAL "Denver")
         set(clock_zone "America/Denver")
      else()
         set(clock_zone "Asia/Kolkata")
      endif()
      add_test(NAME QtAcceptance.OemCreationClock${clock_profile} COMMAND "${Python3_EXECUTABLE}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunOemCreationClock.py"
         "$<TARGET_FILE:GmatOemCreationClockTests>" "${qt_test_startup}" --zone "${clock_zone}")
      set_tests_properties(QtAcceptance.OemCreationClock${clock_profile} PROPERTIES LABELS "qt-acceptance-support;gmat-core"
         TIMEOUT 90 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   add_test(NAME QtAcceptance.OemB1Text COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunOemB1TextSupport.py"
      "$<TARGET_FILE:GmatOemB1TextTests>" "${qt_test_startup}")
   add_test(NAME QtAcceptance.OemFileInvariants COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunOemFileInvariants.py"
      "$<TARGET_FILE:GmatOemFileInvariantTests>" "${qt_test_startup}")
   set_tests_properties(QtAcceptance.OemFileInvariants PROPERTIES
      LABELS "qt-acceptance-support;gmat-core" TIMEOUT 90 RESOURCE_LOCK gmat_qt_engine)
   add_test(NAME QtAcceptance.StmReadOnlyContract COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunStmReadOnlyContract.py"
      "$<TARGET_FILE:GmatStmReadOnlyContractTests>" "${qt_test_startup}")
   set_tests_properties(QtAcceptance.StmReadOnlyContract PROPERTIES
      LABELS "qt-acceptance-support;gmat-core" TIMEOUT 90 RESOURCE_LOCK gmat_qt_engine)
   add_test(NAME QtAcceptance.StmFrameReference COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunStmFrameReference.py"
      "$<TARGET_FILE:GmatStmFrameReferenceTests>" "${qt_test_startup}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/StmFrameReferenceCases.json")
   set_tests_properties(QtAcceptance.StmFrameReference PROPERTIES
      LABELS "qt-acceptance-support;gmat-core" TIMEOUT 90 RESOURCE_LOCK gmat_qt_engine)
   add_test(NAME QtAcceptance.StmDomainAtomicity COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunStmDomainAtomicity.py"
      "$<TARGET_FILE:GmatStmDomainAtomicityTests>" "${qt_test_startup}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/StmDomainAtomicityCases.json")
   set_tests_properties(QtAcceptance.StmDomainAtomicity PROPERTIES
      LABELS "qt-acceptance-support;gmat-core" TIMEOUT 90 RESOURCE_LOCK gmat_qt_engine)
   add_test(NAME QtAcceptance.StmHigherZonal COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunStmHigherZonal.py"
      "$<TARGET_FILE:GmatStmHigherZonalFrameTests>" "${qt_test_startup}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/StmHigherZonalCases.json")
   set_tests_properties(QtAcceptance.StmHigherZonal PROPERTIES
      LABELS "qt-acceptance-support;gmat-core" TIMEOUT 120 RESOURCE_LOCK gmat_qt_engine)
   add_test(NAME QtAcceptance.StmTesseral COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunStmTesseral.py"
      "$<TARGET_FILE:GmatStmTesseralFrameTests>" "${qt_test_startup}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/StmTesseralCases.json")
   set_tests_properties(QtAcceptance.StmTesseral PROPERTIES
      LABELS "qt-acceptance-support;gmat-core" TIMEOUT 120 RESOURCE_LOCK gmat_qt_engine)
   add_test(NAME QtAcceptance.StmSolidTide COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunStmTesseral.py"
      "$<TARGET_FILE:GmatStmTesseralFrameTests>" "${qt_test_startup}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/StmSolidTideCases.json")
   set_tests_properties(QtAcceptance.StmSolidTide PROPERTIES
      LABELS "qt-acceptance-support;gmat-core" TIMEOUT 120 RESOURCE_LOCK gmat_qt_engine)
   add_test(NAME QtAcceptance.StmRelativistic COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunStmRelativistic.py"
      "$<TARGET_FILE:GmatStmRelativisticFrameTests>" "${qt_test_startup}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/StmRelativisticCases.json")
   set_tests_properties(QtAcceptance.StmRelativistic PROPERTIES
      LABELS "qt-acceptance-support;gmat-core" TIMEOUT 120 RESOURCE_LOCK gmat_qt_engine)
   add_test(NAME QtAcceptance.StmRelativisticAMatrix COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunStmRelativistic.py"
      "$<TARGET_FILE:GmatStmRelativisticFrameTests>" "${qt_test_startup}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/StmRelativisticAMatrixCases.json")
   set_tests_properties(QtAcceptance.StmRelativisticAMatrix PROPERTIES
      LABELS "qt-acceptance-support;gmat-core" TIMEOUT 120 RESOURCE_LOCK gmat_qt_engine)
   add_test(NAME QtAcceptance.StmGeodesic COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunStmRelativistic.py"
      "$<TARGET_FILE:GmatStmRelativisticFrameTests>" "${qt_test_startup}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/StmGeodesicCases.json")
   set_tests_properties(QtAcceptance.StmGeodesic PROPERTIES
      LABELS "qt-acceptance-support;gmat-core" TIMEOUT 120 RESOURCE_LOCK gmat_qt_engine)
   foreach(srp_domain Penumbra FullSun Umbra Annular)
      add_test(NAME QtAcceptance.StmSrp${srp_domain} COMMAND "${Python3_EXECUTABLE}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunStmSrp.py"
         "$<TARGET_FILE:GmatStmSrpFrameTests>" "${qt_test_startup}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/StmSrp${srp_domain}Cases.json")
      set_tests_properties(QtAcceptance.StmSrp${srp_domain} PROPERTIES
         LABELS "qt-acceptance-support;gmat-core" TIMEOUT 120 RESOURCE_LOCK gmat_qt_engine)
   endforeach()
   foreach(srp_shape Spad SpadAngular SpadBicubic SpadNadir SpadNadirAngular SpadNadirAMatrix
      NPlate NPlateNadir NPlateNadirVelocity NPlatePenumbra NPlatePenumbraAMatrix NPlateAnnular NPlateUmbra
      Drag DragUnequal DragZeroReference DragAMatrix DragExponential DragExponentialAMatrix
      DragSpadNadir DragSpadNadirAMatrix DragSpadAngular DragSpadAngularVelocity
      FiniteThrust FiniteThrustAMatrix FiniteThrustReports FiniteThrustReportsRestart FiniteThrustMass
      FileThrust FileThrustFrame FileThrustFrameAMatrix FileThrustReports Polyhedron PolyhedronAMatrix External ExternalAMatrix SignedAxes)
      add_test(NAME QtAcceptance.Stm${srp_shape} COMMAND "${Python3_EXECUTABLE}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunStmSrp.py"
         "$<TARGET_FILE:GmatStmSrpFrameTests>" "${qt_test_startup}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/Stm${srp_shape}Cases.json")
      set_tests_properties(QtAcceptance.Stm${srp_shape} PROPERTIES
         LABELS "qt-acceptance-support;gmat-core" TIMEOUT 120 RESOURCE_LOCK gmat_qt_engine)
   endforeach()
   add_test(NAME QtAcceptance.EphemerisConvergence COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunEphemerisConvergence.py"
      "$<TARGET_FILE:GmatEphemerisConvergenceTests>" "${qt_test_startup}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/EphemerisConvergenceCases.json")
   set_tests_properties(QtAcceptance.EphemerisConvergence PROPERTIES
      LABELS "qt-acceptance-support;gmat-core" TIMEOUT 120 RESOURCE_LOCK gmat_qt_engine)
   add_test(NAME QtAcceptance.StmFrameMission COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunStmFrameMission.py"
      "$<TARGET_FILE:GmatStmFrameMissionTests>" "${qt_test_startup}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/StmFrameMissionCases.json")
   set_tests_properties(QtAcceptance.StmFrameMission PROPERTIES
      LABELS "qt-acceptance-support;gmat-core" TIMEOUT 120 RESOURCE_LOCK gmat_qt_engine)
   add_test(NAME QtAcceptance.StmFrameMissionSplit COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunStmFrameMission.py"
      "$<TARGET_FILE:GmatStmFrameMissionTests>" "${qt_test_startup}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/StmFrameMissionSplitCases.json")
   set_tests_properties(QtAcceptance.StmFrameMissionSplit PROPERTIES
      LABELS "qt-acceptance-support;gmat-core" TIMEOUT 120 RESOURCE_LOCK gmat_qt_engine)
   add_test(NAME QtAcceptance.StmBaseAlignment COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunStmBaseAlignment.py"
      "$<TARGET_FILE:GmatStmBaseAlignmentTests>" "${qt_test_startup}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/StmBaseAlignmentCases.json")
   set_tests_properties(QtAcceptance.StmBaseAlignment PROPERTIES
      LABELS "qt-acceptance-support;gmat-core" TIMEOUT 90 RESOURCE_LOCK gmat_qt_engine)
   foreach(stm_function_frame InputFrame LocalFrame)
      add_test(NAME QtAcceptance.StmFunction${stm_function_frame} COMMAND "${Python3_EXECUTABLE}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunStmFunctionFrame.py"
         "$<TARGET_FILE:GmatStmFunctionFrameTests>" "${qt_test_startup}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/StmFunction${stm_function_frame}Case.json")
      set_tests_properties(QtAcceptance.StmFunction${stm_function_frame} PROPERTIES
         LABELS "qt-acceptance-support;gmat-core" TIMEOUT 120 RESOURCE_LOCK gmat_qt_engine)
   endforeach()
   foreach(stm_solver_frame Target Optimize)
      add_test(NAME QtAcceptance.StmSolver${stm_solver_frame} COMMAND "${Python3_EXECUTABLE}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunStmSolverFrame.py"
         "$<TARGET_FILE:GmatStmSolverFrameTests>" "${qt_test_startup}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/StmSolver${stm_solver_frame}Case.json")
      set_tests_properties(QtAcceptance.StmSolver${stm_solver_frame} PROPERTIES
         LABELS "qt-acceptance-support;gmat-core" TIMEOUT 120 RESOURCE_LOCK gmat_qt_engine)
   endforeach()
   add_test(NAME QtAcceptance.StmFunctionRecovery COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunStmFunctionRecovery.py"
      "$<TARGET_FILE:GmatStmFunctionRecoveryTests>" "${qt_test_startup}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/StmFunctionRecoveryCase.json")
   set_tests_properties(QtAcceptance.StmFunctionRecovery PROPERTIES
      LABELS "qt-acceptance-support;gmat-core" TIMEOUT 120 RESOURCE_LOCK gmat_qt_engine)
   add_test(NAME QtAcceptance.StmOwnerFrame COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunStmOwnerFrame.py"
      "$<TARGET_FILE:GmatStmOwnerFrameTests>" "${qt_test_startup}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/StmOwnerFrameCases.json")
   set_tests_properties(QtAcceptance.StmOwnerFrame PROPERTIES
      LABELS "qt-acceptance-support;gmat-core" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
   add_test(NAME QtAcceptance.StmHarmonicFrame COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunStmHarmonicFrame.py"
      "$<TARGET_FILE:GmatStmHarmonicFrameTests>" "${qt_test_startup}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/StmHarmonicFrameCases.json")
   set_tests_properties(QtAcceptance.StmHarmonicFrame PROPERTIES
      LABELS "qt-acceptance-support;gmat-core" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
   foreach(context_gap TargetNestedConstraint FunctionToggleWrite LateCreateTarget
      LateCreateOptimize LateCreateFunction FunctionMisplacedAchieve
      FunctionMisplacedMinimize FunctionDuplicateBegin FunctionDuplicatePrepare)
      add_test(NAME QtAcceptance.CommandContextGap${context_gap} COMMAND "${Python3_EXECUTABLE}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunCommandContextGap.py"
         "$<TARGET_FILE:GmatCommandContextGapTests>" "${qt_test_startup}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/CommandContextGapCases.json" ${context_gap})
      set_tests_properties(QtAcceptance.CommandContextGap${context_gap} PROPERTIES
         LABELS "qt-acceptance-support;gmat-core" TIMEOUT 120 RESOURCE_LOCK gmat_qt_engine)
   endforeach()
   add_test(NAME QtAcceptance.StmHarmonicJ2 COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunStmHarmonicJ2.py"
      "$<TARGET_FILE:GmatStmHarmonicFrameTests>" "${qt_test_startup}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/StmHarmonicJ2Cases.json")
   set_tests_properties(QtAcceptance.StmHarmonicJ2 PROPERTIES
      LABELS "qt-acceptance-support;gmat-core" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
   add_test(NAME QtAcceptance.StmHarmonicJ2Limited COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunStmHarmonicJ2.py"
      "$<TARGET_FILE:GmatStmHarmonicFrameTests>" "${qt_test_startup}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/StmHarmonicJ2LimitedNativeCases.json")
   set_tests_properties(QtAcceptance.StmHarmonicJ2Limited PROPERTIES
      LABELS "qt-acceptance-support;gmat-core" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
   foreach(stm_owner_function InputFrame LocalFrame)
      add_test(NAME QtAcceptance.StmOwnerFunction${stm_owner_function} COMMAND "${Python3_EXECUTABLE}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunStmOwnerFunction.py"
         "$<TARGET_FILE:GmatStmOwnerFunctionTests>" "${qt_test_startup}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/StmOwnerFunction${stm_owner_function}Case.json")
      set_tests_properties(QtAcceptance.StmOwnerFunction${stm_owner_function} PROPERTIES
         LABELS "qt-acceptance-support;gmat-core" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
   endforeach()
   if(UNIX AND NOT APPLE)
      add_test(NAME QtAcceptance.OemNumericFields COMMAND "${Python3_EXECUTABLE}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunOemNumericFields.py"
         "$<TARGET_FILE:GmatOemNumericFieldsTests>" "${qt_test_startup}")
      set_tests_properties(QtAcceptance.OemNumericFields PROPERTIES
         LABELS "qt-acceptance-support;gmat-core" TIMEOUT 90 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtAcceptance.NestedSolverValidation COMMAND "${Python3_EXECUTABLE}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNestedSolverValidation.py"
         "$<TARGET_FILE:GmatNestedSolverValidationTests>" "${qt_test_startup}")
      set_tests_properties(QtAcceptance.NestedSolverValidation PROPERTIES
         LABELS "qt-acceptance-support;gmat-core" TIMEOUT 600 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtAcceptance.OptimizerEndTarget COMMAND "${Python3_EXECUTABLE}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunOptimizerEndTarget.py"
         "$<TARGET_FILE:GmatOptimizerEndTargetTests>" "${qt_test_startup}")
      set_tests_properties(QtAcceptance.OptimizerEndTarget PROPERTIES
         LABELS "qt-acceptance-support;gmat-core" TIMEOUT 600 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtAcceptance.AchieveConstantGoal COMMAND "${Python3_EXECUTABLE}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunAchieveConstantGoal.py"
         "$<TARGET_FILE:GmatAchieveConstantGoalTests>" "${qt_test_startup}")
      set_tests_properties(QtAcceptance.AchieveConstantGoal PROPERTIES
         LABELS "qt-acceptance-support;gmat-core" TIMEOUT 600 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtAcceptance.OrbitParameterEpoch COMMAND "${Python3_EXECUTABLE}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunOrbitParameterEpoch.py"
         "$<TARGET_FILE:GmatOrbitParameterEpochTests>" "${qt_test_startup}")
      set_tests_properties(QtAcceptance.OrbitParameterEpoch PROPERTIES
         LABELS "qt-acceptance-support;gmat-core" TIMEOUT 600 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtAcceptance.PlanetBplaneSamples COMMAND "${Python3_EXECUTABLE}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunPlanetBplaneSamples.py"
         "$<TARGET_FILE:GmatPlanetBplaneSampleTests>" "${qt_test_startup}")
      set_tests_properties(QtAcceptance.PlanetBplaneSamples PROPERTIES
         LABELS "qt-acceptance-support;gmat-core" TIMEOUT 600 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtAcceptance.VaryLiteralControls COMMAND "${Python3_EXECUTABLE}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunVaryLiteralControls.py"
         "$<TARGET_FILE:GmatVaryLiteralControlTests>" "${qt_test_startup}")
      set_tests_properties(QtAcceptance.VaryLiteralControls PROPERTIES
         LABELS "qt-acceptance-support;gmat-core" TIMEOUT 600 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtAcceptance.AchieveOperandRoles COMMAND "${Python3_EXECUTABLE}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunAchieveOperandRoles.py"
         "$<TARGET_FILE:GmatAchieveOperandRoleTests>" "${qt_test_startup}")
      set_tests_properties(QtAcceptance.AchieveOperandRoles PROPERTIES
         LABELS "qt-acceptance-support;gmat-core" TIMEOUT 600 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtAcceptance.ConstraintOperandRoles COMMAND "${Python3_EXECUTABLE}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunConstraintOperandRoles.py"
         "$<TARGET_FILE:GmatConstraintOperandRoleTests>" "${qt_test_startup}")
      set_tests_properties(QtAcceptance.ConstraintOperandRoles PROPERTIES
         LABELS "qt-acceptance-support;gmat-core" TIMEOUT 600 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtAcceptance.EphemerisCountPolicies COMMAND "${Python3_EXECUTABLE}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunEphemerisCountPolicies.py"
         "$<TARGET_FILE:GmatEphemerisCountPolicyTests>" "${qt_test_startup}")
      set_tests_properties(QtAcceptance.EphemerisCountPolicies PROPERTIES
         LABELS "qt-acceptance-support;gmat-core" TIMEOUT 600 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtAcceptance.MatlabServiceResources COMMAND "${Python3_EXECUTABLE}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunMatlabServiceResources.py"
         "$<TARGET_FILE:GmatMatlabServiceResourceTests>" "${qt_test_startup}")
      set_tests_properties(QtAcceptance.MatlabServiceResources PROPERTIES
         LABELS "qt-acceptance-support;gmat-core" TIMEOUT 600 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtAcceptance.SpkStartBoundary COMMAND "${Python3_EXECUTABLE}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunSpkStartBoundaries.py"
         "$<TARGET_FILE:GmatEphemerisCountPolicyTests>" "${qt_test_startup}")
      set_tests_properties(QtAcceptance.SpkStartBoundary PROPERTIES
         LABELS "qt-acceptance-support;gmat-core" TIMEOUT 600 RESOURCE_LOCK gmat_qt_engine)
      add_test(NAME QtAcceptance.OrbitOriginEpoch COMMAND "${Python3_EXECUTABLE}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunOrbitOriginEpoch.py"
         "$<TARGET_FILE:GmatOrbitOriginEpochTests>" "${qt_test_startup}")
      set_tests_properties(QtAcceptance.OrbitOriginEpoch PROPERTIES
         LABELS "qt-acceptance-support;gmat-core" TIMEOUT 600 RESOURCE_LOCK gmat_qt_engine)
      if(TARGET GmatConsole)
         add_test(NAME QtAcceptance.CustomFovNativePaths COMMAND "${Python3_EXECUTABLE}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunCustomFovNativePaths.py"
            "$<TARGET_FILE:GmatCustomFovNativePathsTests>" "$<TARGET_FILE:GmatConsole>" "${qt_test_startup}")
         set_tests_properties(QtAcceptance.CustomFovNativePaths PROPERTIES
            LABELS "qt-acceptance-support;gmat-core;native-console" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      endif()
   endif()
   set_tests_properties(QtAcceptance.OemB1Text PROPERTIES LABELS "qt-acceptance-support;gmat-core"
      TIMEOUT 90 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   add_test(NAME QtAcceptance.OemOutputTimeWriter COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunOemOutputTimeSupport.py"
      "$<TARGET_FILE:GmatOemOutputTimeWriterTests>" "${qt_test_startup}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/OemOutputTimeSupportCases.json")
   set_tests_properties(QtAcceptance.OemOutputTimeWriter PROPERTIES LABELS "qt-acceptance-support;gmat-core"
      TIMEOUT 90 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   foreach(function_binding DryMass TotalMass RMAG C3Energy Cartesian A1ModJulian CurrA1MJD UTCGregorian FuelMass OrbitSTM OrbitSTMA OrbitSTMB OrbitSTMC OrbitSTMD)
      add_test(NAME QtGui.NasaFunctionParameterBinding${function_binding} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionParameterBindingTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionParameterBindingCases.json" ${function_binding})
      set_tests_properties(QtGui.NasaFunctionParameterBinding${function_binding} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(function_field_binding AtmosDensityScaleFactor AtmosDensityScaleFactorSigma Cd CdSigma Cr CrSigma DragArea DryCenterOfMassX DryCenterOfMassY DryCenterOfMassZ DryMomentOfInertiaXX DryMomentOfInertiaXY DryMomentOfInertiaXZ DryMomentOfInertiaYY DryMomentOfInertiaYZ DryMomentOfInertiaZZ SPADDragScaleFactor SPADDragScaleFactorSigma SPADSRPScaleFactor SPADSRPScaleFactorSigma SRPArea SystemCenterOfMassX SystemCenterOfMassY SystemCenterOfMassZ SystemMomentOfInertiaXX SystemMomentOfInertiaXY SystemMomentOfInertiaXZ SystemMomentOfInertiaYY SystemMomentOfInertiaYZ SystemMomentOfInertiaZZ)
      add_test(NAME QtGui.NasaFunctionSpacecraftFieldBinding${function_field_binding} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionSpacecraftFieldBindingTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionSpacecraftFieldCases.json" ${function_field_binding})
      set_tests_properties(QtGui.NasaFunctionSpacecraftFieldBinding${function_field_binding} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(function_burn_binding Element1Bare Element1Frame Element2Bare Element2Frame Element3Bare Element3Frame VBare VFrame NBare NFrame BBare BFrame)
      add_test(NAME QtGui.NasaFunctionBurnParameterBinding${function_burn_binding} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionBurnParameterBindingTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionBurnParameterCases.json" ${function_burn_binding})
      set_tests_properties(QtGui.NasaFunctionBurnParameterBinding${function_burn_binding} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(function_finite_binding TotalMassFlowRate TotalAcceleration1 TotalAcceleration2 TotalAcceleration3 TotalThrust1 TotalThrust2 TotalThrust3)
      add_test(NAME QtGui.NasaFunctionFiniteBurnBinding${function_finite_binding} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionFiniteBurnBindingTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionFiniteBurnCases.json" ${function_finite_binding})
      set_tests_properties(QtGui.NasaFunctionFiniteBurnBinding${function_finite_binding} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(function_solver_binding SolverState SolverStatus SolverStateScoped SolverStatusScoped)
      add_test(NAME QtGui.NasaFunctionSolverParameterBinding${function_solver_binding} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionSolverParameterBindingTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionSolverParameterCases.json" ${function_solver_binding})
      set_tests_properties(QtGui.NasaFunctionSolverParameterBinding${function_solver_binding} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(solver_external_clone_probe SolverState SolverStatus)
      set_tests_properties(QtGui.NasaFunctionSolverParameterBinding${solver_external_clone_probe} PROPERTIES LABELS "qt-gui;qt-gui-solver-external-clone-probe")
   endforeach()
   foreach(function_hardware_binding FuelCenterOfMassX FuelCenterOfMassY FuelCenterOfMassZ FuelCenterOfMassX_BCS FuelCenterOfMassY_BCS FuelCenterOfMassZ_BCS FuelMomentOfInertiaXX FuelMomentOfInertiaXY FuelMomentOfInertiaXZ FuelMomentOfInertiaYY FuelMomentOfInertiaYZ FuelMomentOfInertiaZZ FuelMomentOfInertiaXX_BCS FuelMomentOfInertiaXY_BCS FuelMomentOfInertiaXZ_BCS FuelMomentOfInertiaYY_BCS FuelMomentOfInertiaYZ_BCS FuelMomentOfInertiaZZ_BCS Pressure Temperature RefTemperature Volume FuelDensity DutyCycle ThrustScaleFactor GravitationalAccel C1 C2 C3 C4 C5 C6 C7 C8 C9 C10 C11 C12 C13 C14 C15 C16 K1 K2 K3 K4 K5 K6 K7 K8 K9 K10 K11 K12 K13 K14 K15 K16 ThrustDirection1 ThrustDirection2 ThrustDirection3)
      add_test(NAME QtGui.NasaFunctionHardwareParameterBinding${function_hardware_binding} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionHardwareParameterBindingTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionHardwareParameterCases.json" ${function_hardware_binding})
      set_tests_properties(QtGui.NasaFunctionHardwareParameterBinding${function_hardware_binding} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(function_vector_assignment ThrustAngle1N1 ThrustAngle1N3 ThrustAngle1N4 ThrustAngle2N1 ThrustAngle2N3 ThrustAngle2N4)
      add_test(NAME QtGui.NasaFunctionVectorAssignment${function_vector_assignment} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionVectorAssignmentTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionThrustAngleParameterCases.json" ${function_vector_assignment})
      set_tests_properties(QtGui.NasaFunctionVectorAssignment${function_vector_assignment} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(function_special_orbit PlanetodeticRMAGRead PlanetodeticRMAGWrite PlanetodeticLONRead PlanetodeticLONWrite PlanetodeticLATRead PlanetodeticLATWrite PlanetodeticVMAGRead PlanetodeticVMAGWrite PlanetodeticAZIRead PlanetodeticAZIWrite PlanetodeticHFPARead PlanetodeticHFPAWrite PlanetodeticRead AltitudeRead IncomingRadPerRead IncomingRadPerWrite IncomingC3EnergyRead IncomingC3EnergyWrite IncomingRHARead IncomingRHAWrite IncomingDHARead IncomingDHAWrite IncomingBVAZIRead IncomingBVAZIWrite IncomingAsymptoteRead OutgoingRadPerRead OutgoingRadPerWrite OutgoingC3EnergyRead OutgoingC3EnergyWrite OutgoingRHARead OutgoingRHAWrite OutgoingDHARead OutgoingDHAWrite OutgoingBVAZIRead OutgoingBVAZIWrite OutgoingAsymptoteRead BrouwerShortSMARead BrouwerShortSMAWrite BrouwerShortECCRead BrouwerShortECCWrite BrouwerShortINCRead BrouwerShortINCWrite BrouwerShortRAANRead BrouwerShortRAANWrite BrouwerShortAOPRead BrouwerShortAOPWrite BrouwerShortMARead BrouwerShortMAWrite BrouwerLongSMARead BrouwerLongSMAWrite BrouwerLongECCRead BrouwerLongECCWrite BrouwerLongINCRead BrouwerLongINCWrite BrouwerLongRAANRead BrouwerLongRAANWrite BrouwerLongAOPRead BrouwerLongAOPWrite BrouwerLongMARead BrouwerLongMAWrite BrouwerMeanShortRead BrouwerMeanLongRead BdotTRead BdotRRead BVectorMagRead BVectorAngleRead)
      add_test(NAME QtGui.NasaFunctionSpecialOrbitBinding${function_special_orbit} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionSpecialOrbitBindingTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionSpecialOrbitCases.json" ${function_special_orbit})
      set_tests_properties(QtGui.NasaFunctionSpecialOrbitBinding${function_special_orbit} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()

   foreach(function_environment_parameter SMADot EquinoctialHDot EquinoctialKDot EquinoctialPDot EquinoctialQDot TLONGDot MHA Longitude Latitude LST BetaAngle OrbitErrorCovariance OrbitTime Acceleration AccelerationX AccelerationY AccelerationZ AtmosDensity BurnTorque GravityTorque SRPTorque TotalTorque SurfaceHeight)
      add_test(NAME QtGui.NasaFunctionEnvironmentBinding${function_environment_parameter}Read COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionEnvironmentBindingTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionEnvironmentCases.json" ${function_environment_parameter}Read "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/FunctionEnvironmentBindingOracle.py")
      set_tests_properties(QtGui.NasaFunctionEnvironmentBinding${function_environment_parameter}Read PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()

   foreach(function_conic_parameter SMARead SMAWrite ECCRead ECCWrite INCRead INCWrite RAANRead RAANWrite RADNRead RADNWrite AOPRead AOPWrite TARead TAWrite MARead EARead HARead MMRead KeplerianRead RadApoRead RadApoWrite RadPerRead RadPerWrite ModKeplerianRead RARead RAWrite DECRead DECWrite VMAGRead VMAGWrite RAVRead RAVWrite DECVRead DECVWrite AZIRead AZIWrite FPARead FPAWrite SphericalRADECRead SphericalAZFPARead EquinoctialHRead EquinoctialHWrite EquinoctialKRead EquinoctialKWrite EquinoctialPRead EquinoctialPWrite EquinoctialQRead EquinoctialQWrite MLONGRead MLONGWrite EquinoctialRead SemilatusRectumRead SemilatusRectumWrite ModEquinoctialFRead ModEquinoctialFWrite ModEquinoctialGRead ModEquinoctialGWrite ModEquinoctialHRead ModEquinoctialHWrite ModEquinoctialKRead ModEquinoctialKWrite TLONGRead TLONGWrite ModEquinoctialRead AltEquinoctialPRead AltEquinoctialPWrite AltEquinoctialQRead AltEquinoctialQWrite DelaunaylRead DelaunaylWrite DelaunaygRead DelaunaygWrite DelaunayhRead DelaunayhWrite DelaunayLRead DelaunayLWrite DelaunayGRead DelaunayGWrite DelaunayHRead DelaunayHWrite DelaunayRead VelApoapsisRead VelPeriapsisRead ApoapsisRead PeriapsisRead OrbitPeriodRead EnergyRead HMAGRead HXRead HYRead HZRead DLARead RLARead)
      add_test(NAME QtGui.NasaFunctionConicParameterBinding${function_conic_parameter} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionConicParameterBindingTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionConicParameterCases.json" ${function_conic_parameter})
      set_tests_properties(QtGui.NasaFunctionConicParameterBinding${function_conic_parameter} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()

   foreach(function_time_parameter A1Gregorian TAIModJulian TAIGregorian TTModJulian TTGregorian TDBModJulian TDBGregorian UTCModJulian ElapsedDays ElapsedSecs A1ModJulian CurrA1MJD UTCGregorian)
      add_test(NAME QtGui.NasaFunctionTimeParameterBinding${function_time_parameter} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionTimeParameterBindingTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionTimeParameterCases.json" ${function_time_parameter})
      set_tests_properties(QtGui.NasaFunctionTimeParameterBinding${function_time_parameter} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(function_cartesian_frame XBare XFrame YBare YFrame ZBare ZFrame VXBare VXFrame VYBare VYFrame VZBare VZFrame CartesianBare CartesianFrame)
      add_test(NAME QtGui.NasaFunctionCartesianFrameBinding${function_cartesian_frame} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionCartesianFrameBindingTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionCartesianFrameCases.json" ${function_cartesian_frame})
      set_tests_properties(QtGui.NasaFunctionCartesianFrameBinding${function_cartesian_frame} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(function_attitude_parameter DCM11 DCM12 DCM13 DCM21 DCM22 DCM23 DCM31 DCM32 DCM33 DirectionCosineMatrix EulerAngle1 EulerAngle2 EulerAngle3 MRP1 MRP2 MRP3 Q1 Q2 Q3 Q4 Quaternion AngularVelocityX AngularVelocityY AngularVelocityZ EulerAngleRate1 EulerAngleRate2 EulerAngleRate3 BodyAlignmentVectorX BodyAlignmentVectorY BodyAlignmentVectorZ BodyConstraintVectorX BodyConstraintVectorY BodyConstraintVectorZ Attitude AttitudeReferenceBody AttitudeConstraintType DCM11WritableProbe DCM12WritableProbe DCM13WritableProbe DCM21WritableProbe DCM22WritableProbe DCM23WritableProbe DCM31WritableProbe DCM32WritableProbe DCM33WritableProbe EulerAngle1WritableProbe EulerAngle2WritableProbe EulerAngle3WritableProbe MRP1WritableProbe MRP2WritableProbe MRP3WritableProbe QuaternionWritableProbe AngularVelocityXWritableProbe AngularVelocityYWritableProbe AngularVelocityZWritableProbe EulerAngleRate1WritableProbe EulerAngleRate2WritableProbe EulerAngleRate3WritableProbe BodyAlignmentVectorXWritableProbe BodyAlignmentVectorYWritableProbe BodyAlignmentVectorZWritableProbe BodyConstraintVectorXWritableProbe BodyConstraintVectorYWritableProbe BodyConstraintVectorZWritableProbe MRP1NativeWritableProbe MRP2NativeWritableProbe MRP3NativeWritableProbe)
      add_test(NAME QtGui.NasaFunctionAttitudeParameterBinding${function_attitude_parameter} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionAttitudeParameterBindingTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionAttitudeParameterCases.json" ${function_attitude_parameter})
      set_tests_properties(QtGui.NasaFunctionAttitudeParameterBinding${function_attitude_parameter} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      if(function_attitude_parameter MATCHES "WritableProbe$")
         set_tests_properties(QtGui.NasaFunctionAttitudeParameterBinding${function_attitude_parameter} PROPERTIES LABELS "qt-gui;qt-gui-attitude-writable-probe")
      endif()
      if(function_attitude_parameter MATCHES "NativeWritableProbe$")
         set_tests_properties(QtGui.NasaFunctionAttitudeParameterBinding${function_attitude_parameter} PROPERTIES LABELS "qt-gui;qt-gui-attitude-native-writable-probe")
      endif()
   endforeach()
   foreach(function_derived_thruster ThrustMagnitude Isp MassFlowRate)
      add_test(NAME QtGui.NasaFunctionDerivedThrusterBinding${function_derived_thruster} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionDerivedThrusterBindingTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionDerivedThrusterCases.json" ${function_derived_thruster})
      set_tests_properties(QtGui.NasaFunctionDerivedThrusterBinding${function_derived_thruster} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(function_rotation_binding R_SB11 R_SB11WritableProbe R_SB12 R_SB12WritableProbe R_SB13 R_SB13WritableProbe R_SB21 R_SB21WritableProbe R_SB22 R_SB22WritableProbe R_SB23 R_SB23WritableProbe R_SB31 R_SB31WritableProbe R_SB32 R_SB32WritableProbe R_SB33 R_SB33WritableProbe)
      add_test(NAME QtGui.NasaFunctionRotationParameterBinding${function_rotation_binding} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionRotationParameterBindingTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionRotationParameterCases.json" ${function_rotation_binding})
      set_tests_properties(QtGui.NasaFunctionRotationParameterBinding${function_rotation_binding} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      if(function_rotation_binding MATCHES "WritableProbe$")
         set_tests_properties(QtGui.NasaFunctionRotationParameterBinding${function_rotation_binding} PROPERTIES LABELS "qt-gui;qt-gui-rotation-writable-probe")
      endif()
   endforeach()
   foreach(function_plate_binding AreaCoefficient SpecularFraction DiffuseFraction Area LitFraction PlateNormal PlateNormalHistoryFile AreaCoefficientSigma SpecularFractionSigma DiffuseFractionSigma PlateX PlateY PlateZ)
      add_test(NAME QtGui.NasaFunctionPlateParameterBinding${function_plate_binding} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionPlateParameterBindingTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionPlateParameterCases.json" ${function_plate_binding})
      set_tests_properties(QtGui.NasaFunctionPlateParameterBinding${function_plate_binding} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(function_power_binding TotalPowerAvailable RequiredBusPower ThrustPowerAvailable TotalPowerAvailableSelfReferencedEpoch RequiredBusPowerSelfReferencedEpoch ThrustPowerAvailableSelfReferencedEpoch)
      add_test(NAME QtGui.NasaFunctionPowerParameterBinding${function_power_binding} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionPowerParameterBindingTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionPowerParameterCases.json" ${function_power_binding})
      set_tests_properties(QtGui.NasaFunctionPowerParameterBinding${function_power_binding} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(power_absolute_epoch_probe TotalPowerAvailable RequiredBusPower ThrustPowerAvailable)
      set_tests_properties(QtGui.NasaFunctionPowerParameterBinding${power_absolute_epoch_probe} PROPERTIES LABELS "qt-gui;qt-gui-power-absolute-epoch-probe")
   endforeach()
   foreach(function_thrust_angle ThrustAngle1N1 ThrustAngle1N3 ThrustAngle1N4 ThrustAngle2N1 ThrustAngle2N3 ThrustAngle2N4)
      add_test(NAME QtGui.NasaFunctionThrustAngleParameterBinding${function_thrust_angle} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionThrustAngleParameterBindingTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionThrustAngleParameterCases.json" ${function_thrust_angle})
      set_tests_properties(QtGui.NasaFunctionThrustAngleParameterBinding${function_thrust_angle} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   if(TARGET GmatQtThrustAngleParameterNativeTests)
      foreach(thrust_angle_type ThrustAngle1 ThrustAngle2)
         foreach(thrust_angle_mode Binding Full)
            add_test(NAME QtAcceptance.${thrust_angle_type}Native${thrust_angle_mode} COMMAND "$<TARGET_FILE:GmatQtThrustAngleParameterNativeTests>" "${qt_test_startup}" ${thrust_angle_type} ${thrust_angle_mode})
            set_tests_properties(QtAcceptance.${thrust_angle_type}Native${thrust_angle_mode} PROPERTIES LABELS "qt-gui;qt-acceptance-support;gmat-core" TIMEOUT 30 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
         endforeach()
      endforeach()
   endif()
   foreach(finite_readonly TotalMassFlowRate TotalAcceleration1 TotalAcceleration2 TotalAcceleration3 TotalThrust1 TotalThrust2 TotalThrust3)
      add_test(NAME QtGui.NasaFiniteBurnReadOnly${finite_readonly} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFiniteBurnReadOnlyTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFiniteBurnReadOnlyCases.json" ${finite_readonly})
      set_tests_properties(QtGui.NasaFiniteBurnReadOnly${finite_readonly} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(function_field_binding SystemCenterOfMassXInitialized SystemCenterOfMassYInitialized SystemCenterOfMassZInitialized SystemMomentOfInertiaXXInitialized SystemMomentOfInertiaXYInitialized SystemMomentOfInertiaXZInitialized SystemMomentOfInertiaYYInitialized SystemMomentOfInertiaYZInitialized SystemMomentOfInertiaZZInitialized)
      add_test(NAME QtGui.NasaFunctionSpacecraftFieldBinding${function_field_binding} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionSpacecraftFieldBindingTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionSpacecraftFieldCases.json" ${function_field_binding})
      set_tests_properties(QtGui.NasaFunctionSpacecraftFieldBinding${function_field_binding} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(unmodeled_system_property SystemCenterOfMassX SystemCenterOfMassY SystemCenterOfMassZ SystemMomentOfInertiaXX SystemMomentOfInertiaXY SystemMomentOfInertiaXZ SystemMomentOfInertiaYY SystemMomentOfInertiaYZ SystemMomentOfInertiaZZ)
      set_tests_properties(QtGui.NasaFunctionSpacecraftFieldBinding${unmodeled_system_property} PROPERTIES LABELS "qt-gui;qt-gui-unmodeled-system-property-probe")
   endforeach()
   foreach(function_attitude CoordinateSystemFixed Spinner PrecessingSpinner NadirPointing CCSDSAEM SpiceAttitude ThreeAxisKinematic CommandableNadirPointing)
      add_test(NAME QtGui.NasaFunctionAttitude${function_attitude} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionRemainingResourceTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionAttitudeResourceCases.json" ${function_attitude})
      set_tests_properties(QtGui.NasaFunctionAttitude${function_attitude} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   set(function_owned_named_types RungeKutta89 PrinceDormand78 PrinceDormand45 RungeKutta68 RungeKutta56 AdamsBashforthMoulton SPK Code500 STK CCSDSOEM RungeKutta4 BulirschStoer PrinceDormand853 SPICESGP4 MJ2000Eq MJ2000Ec TOEEq TOEEc MOEEq MOEEc TODEq TODEc MODEq MODEc ObjectReferenced Equator BodyFixed BodyInertial GSE GSM Topocentric LocalAlignedConstrained SPICE ICRF BodySpinSun TEME CoordinateSystemFixed Spinner PrecessingSpinner NadirPointing CCSDSAEM SpiceAttitude ThreeAxisKinematic CommandableNadirPointing MathElement Add Divide Multiply Negate Subtract Abs Ceil Exp Fix Floor Log Log10 Min Mod Power Sqrt Cross Det Diag Inv Norm Rand Randn Transpose Sin Cos Tan Asin Acos Atan Atan2 DegToRad RadToDeg Deg2Rad Rad2Deg Sprintf Strcat Strcmp Strfind Strrep Substr Strlen FunctionRunner)
   foreach(function_owned_named IN LISTS function_owned_named_types)
      add_test(NAME QtGui.NasaFunctionOwnedNamed${function_owned_named} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionOwnedNamedTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionOwnedNamedCases.json" ${function_owned_named})
      set_tests_properties(QtGui.NasaFunctionOwnedNamed${function_owned_named} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(function_remaining_resource Spacecraft ForceModel ODEModel PointMassForce GravityField SolarRadiationPressure DragForce FiniteThrust RelativisticCorrection ExternalModel PolyhedronGravityModel Exponential MSISE90 JacchiaRoberts MSISE86 NRLMSISE00 StopCondition BatchEstimatorInv VF13ad TextEphemFile MessageWindow XYPlot EphemerisFile OpenGLPlot Enhanced3DView GroundTrackPlot GroundTrack OwnedPlot DynamicDataDisplay CustomFOV FuelTank Thruster Imager EclipseLocator ContactLocator IntrusionLocator TrackingFileSet AcceptFilter RejectFilter FileInterface ThrustHistoryFile ThrustSegment PlanetographicRegion StateNoiseCompensation Smoother)
      add_test(NAME QtGui.NasaFunctionRemainingResource${function_remaining_resource} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionRemainingResourceTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionRemainingResourceCases.json" ${function_remaining_resource})
      set_tests_properties(QtGui.NasaFunctionRemainingResource${function_remaining_resource} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(function_global_resource ChemicalTank ChemicalThruster Transmitter Transponder GroundStation ImpulsiveBurn DifferentialCorrector BatchEstimator ExtendedKalmanFilter Simulator Yukon ElectricTank ElectricThruster SolarPowerSystem NuclearPowerSystem ConicalFOV RectangularFOV ErrorModel ProcessNoiseModel EstimatedParameter OrbitView ReportFile Plate FirstOrderGaussMarkov Receiver Antenna Formation FiniteBurn)
      add_test(NAME QtGui.NasaFunctionGlobalResource${function_global_resource} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionGlobalResourceTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionGlobalResourceCases.json" ${function_global_resource})
      set_tests_properties(QtGui.NasaFunctionGlobalResource${function_global_resource} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   add_test(NAME QtGui.NasaFunctionGlobalUserString COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
      "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionGlobalResourceTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionGlobalUserResourceCases.json" String)
   set_tests_properties(QtGui.NasaFunctionGlobalUserString PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   if(TARGET GmatFirstOrderGaussMarkovCopyTests)
      add_test(NAME QtAcceptance.FirstOrderGaussMarkovCopy COMMAND GmatFirstOrderGaussMarkovCopyTests)
      set_tests_properties(QtAcceptance.FirstOrderGaussMarkovCopy PROPERTIES LABELS "qt-support;gmat-core" TIMEOUT 30)
   endif()
   if(TARGET GmatSncProcessNoiseStateTests)
      add_qt_test(QtAcceptance.SncProcessNoiseState GmatSncProcessNoiseStateTests "${qt_test_startup}")
      set_tests_properties(QtAcceptance.SncProcessNoiseState PROPERTIES
         LABELS "qt-acceptance-support;gmat-core" TIMEOUT 60 RESOURCE_LOCK gmat_qt_engine)
   endif()
   foreach(function_factory_resource Plate FirstOrderGaussMarkov)
      if(function_factory_resource STREQUAL "FirstOrderGaussMarkov" AND DEFINED PLUGIN_EKF AND NOT PLUGIN_EKF)
         continue()
      endif()
      add_test(NAME QtGui.NasaFunctionFactory${function_factory_resource} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionResourceTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFunctionAdditionalFactoryCases.json" ${function_factory_resource})
      set_tests_properties(QtGui.NasaFunctionFactory${function_factory_resource} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(function_navigation_scope NestedBranch Expression)
      add_test(NAME QtGui.NasaFunctionNavigationScope${function_navigation_scope} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFunctionNavigationScopeTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/script-event-backends/Navigation.json" ${function_navigation_scope})
      set_tests_properties(QtGui.NasaFunctionNavigationScope${function_navigation_scope} PROPERTIES LABELS qt-gui TIMEOUT 300 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   add_test(NAME QtGui.NasaNestedBatchOptimizeVF13adUnconstrained COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
      "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaNestedBatchTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/nested-batch/OptimizeVF13adUnconstrained.json" OptimizeVF13ad)
   set_tests_properties(QtGui.NasaNestedBatchOptimizeVF13adUnconstrained PROPERTIES LABELS qt-gui TIMEOUT 600 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   foreach(batch_edge Stop Singular IterationLimit InvalidSolveFors)
      add_test(NAME QtGui.NasaBatchOutputEdge${batch_edge} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaBatchOutputEdgeTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/batch-output-edges/${batch_edge}.json" ${batch_edge})
      set_tests_properties(QtGui.NasaBatchOutputEdge${batch_edge} PROPERTIES LABELS qt-gui TIMEOUT 300 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   add_test(NAME QtGui.NasaBatchOutputEdgeInternalRankDeficient COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
      "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaBatchOutputEdgeTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/batch-output-edges/InternalRankDeficient.json" Singular)
   set_tests_properties(QtGui.NasaBatchOutputEdgeInternalRankDeficient PROPERTIES LABELS qt-gui TIMEOUT 300 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   foreach(filter_stk_case Filter Smoother)
      add_test(NAME QtGui.NasaFilterStk${filter_stk_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaFilterStkTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/filter-stk/${filter_stk_case}.json" ${filter_stk_case})
      set_tests_properties(QtGui.NasaFilterStk${filter_stk_case} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(terminal_case NestedDC NestedYukon)
      add_test(NAME QtGui.NasaTerminalEphemeris${terminal_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaTerminalEphemerisTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/terminal-ephemeris/${terminal_case}.json" ${terminal_case})
      set_tests_properties(QtGui.NasaTerminalEphemeris${terminal_case} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(interrupted_family NestedDC NestedYukon)
      foreach(interrupted_mode StopCommand DebuggerStop RuntimeError)
         set(interrupted_case "${interrupted_family}${interrupted_mode}")
         add_test(NAME QtGui.NasaInterruptedEphemeris${interrupted_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaInterruptedEphemerisTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/interrupted-ephemeris/${interrupted_case}.json" ${interrupted_case})
         set_tests_properties(QtGui.NasaInterruptedEphemeris${interrupted_case} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
   endforeach()
   foreach(nested_ephemeris_case NestedDC NestedYukon)
      add_test(NAME QtGui.NasaNestedEphemeris${nested_ephemeris_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1" "$<TARGET_FILE:GmatQtNasaNestedEphemerisTests>" "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/nested-ephemeris/${nested_ephemeris_case}.json" ${nested_ephemeris_case})
      set_tests_properties(QtGui.NasaNestedEphemeris${nested_ephemeris_case} PROPERTIES LABELS qt-gui TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(solver_ephemeris_case Target Optimize)
      add_qt_test(QtGui.NasaSolverEphemeris${solver_ephemeris_case} GmatQtNasaSolverEphemerisTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSolverEphemerisCases.json" ${solver_ephemeris_case})
   endforeach()
   foreach(oem_text_case Normal IdAt254 SpacedId IdOver254 UnicodeId EmptyId BlankId)
      add_qt_test(QtGui.NasaOemTextFields${oem_text_case} GmatQtNasaOemTextFieldsTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaOemTextFieldsCases.json" ${oem_text_case})
   endforeach()
   foreach(oem_frame_case EarthEquator_XY EarthEquator_YZ EarthEquator_ZX EarthEcliptic_XY EarthEcliptic_YZ EarthEcliptic_ZX RelativeEquator_XY RelativeEquator_YZ RelativeEquator_ZX)
      add_qt_test(QtGui.NasaOemFrameState${oem_frame_case} GmatQtNasaOemFrameStateTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaOemFrameStateCases.json" ${oem_frame_case})
   endforeach()
   foreach(oem_time_epoch J2000 April2000 Leap2016)
      foreach(oem_time_system A1 TAI UTC TT TDB)
         add_qt_test(QtGui.NasaOemOutputTime${oem_time_system}_${oem_time_epoch} GmatQtNasaOemOutputTimeTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaOemOutputTimeCases.json" ${oem_time_system}_${oem_time_epoch})
      endforeach()
   endforeach()
   add_qt_test(QtGui.NasaOemOutputTimeTAI_TTInputWindow GmatQtNasaOemOutputTimeTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaOemOutputTimeCases.json" TAI_TTInputWindow)
   foreach(case_name Frames UsableInterval GapEndpoint OrderedSegments LagrangeOrders RoundedInteriorSample)
      add_qt_test(QtGui.OemSegment${case_name} GmatOemSegmentCoverageTests "${qt_test_startup}" "${case_name}")
   endforeach()
   add_qt_test(QtGui.OemPortableInterpolationPolicy GmatQtOemPortablePolicyTests "${qt_test_startup}" Policy)
   add_qt_test(QtGui.OemHermiteNarrowAtLast GmatQtOemHermiteTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaOemShortWindowCases.json" NarrowAtLast)
   add_qt_test(QtGui.OemHermiteSingleRecord GmatQtOemHermiteTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaOemShortWindowCases.json" EqualBetween)
   add_qt_test(QtGui.OemHermiteLongBuffer GmatQtOemHermiteTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaOemShortWindowCases.json" LongInitial)
   add_qt_test(QtGui.OemHermiteSegmentReset GmatQtOemHermiteTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaOemShortWindowCases.json" WindowSplit)
   add_qt_test(QtGui.OemFractionalGrid GmatQtOemHermiteTests FractionalGrid)
   add_qt_test(QtGui.OemHermiteFixedStep GmatQtOemHermiteTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaOemRecordSupportCases.json" ThreeRecords)

   foreach(oem_window_case EqualBetween InitialOnly FinalOnly Interior NarrowInterior LongInitial NarrowAtLast AtInitial FinalAligned WindowSplit)
      add_qt_test(QtGui.NasaOemShortWindow${oem_window_case} GmatQtNasaOemRecordSupportTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaOemShortWindowCases.json" ${oem_window_case})
   endforeach()
   foreach(oem_record_case ShortArc SparseArc ThreeRecords MultiBuffer OneRecord LongThenShort)
      add_qt_test(QtGui.NasaOemRecordSupport${oem_record_case} GmatQtNasaOemRecordSupportTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaOemRecordSupportCases.json" ${oem_record_case})
   endforeach()
   foreach(ephemeris_sampling_case FixedAligned FixedRemainder RawSteps UserInterval AssignmentBoundary ManeuverBoundary DynamicsBoundary ToggleGap ShortArc)
      add_qt_test(QtGui.NasaEphemerisSampling${ephemeris_sampling_case} GmatQtNasaEphemerisSamplingTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaEphemerisSamplingCases.json" ${ephemeris_sampling_case})
   endforeach()
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      foreach(interface_delivery_case ExplicitStartup Positional)
         add_test(NAME QtGui.NativeNasaInterfaceDelivery${interface_delivery_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaInterfaceDeliveryTests> "${qt_test_startup}" $<TARGET_FILE:GmatConsole> "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaInterfaceDeliveryCases.json" ${interface_delivery_case})
         set_tests_properties(QtGui.NativeNasaInterfaceDelivery${interface_delivery_case} PROPERTIES LABELS qt-gui TIMEOUT 180)
      endforeach()
      foreach(spk_output_case Degree1 Degree3 Degree5 Degree7 Degree9)
         add_test(NAME QtGui.NativeNasaSpkOutput${spk_output_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaSpkOutputTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSpkOutputCases.json" ${spk_output_case})
         set_tests_properties(QtGui.NativeNasaSpkOutput${spk_output_case} PROPERTIES LABELS qt-gui TIMEOUT 300)
      endforeach()
   endif()
   add_qt_test(QtGui.Ephemeris GmatQtEphemerisTests "${qt_test_startup}")
   add_qt_test(QtGui.DynamicData GmatQtDynamicDataTests "${qt_test_startup}")
   add_qt_test(QtGui.CalculatedPoints GmatQtCalculatedPointTests "${qt_test_startup}")
   add_qt_test(QtGui.DataInterface GmatQtDataInterfaceTests "${qt_test_startup}")
   add_qt_test(QtGui.Estimation GmatQtEstimationTests "${qt_test_startup}")
   add_qt_test(QtGui.Parameters GmatQtParameterTests "${qt_test_startup}")
   add_qt_test(QtGui.Paths GmatQtPathTests "${qt_test_startup}")
   add_qt_test(QtGui.FileThrustCardinality GmatQtFileThrustCardinalityTests "${qt_test_startup}")
   add_qt_test(QtGui.PythonPaths GmatQtPythonPathTests "${qt_test_startup}" "$<TARGET_FILE:GmatQt>")
   add_qt_test(QtGui.ScriptAssets GmatQtPathTests "${qt_test_startup}" --script-assets)
   set_property(TEST QtGui.ScriptAssets APPEND PROPERTY LABELS qt-acceptance-offscreen)
   add_qt_test(QtGui.SolarSystem GmatQtSolarSystemTests "${qt_test_startup}")
   add_qt_test(QtGui.CelestialBodies GmatQtCelestialBodyTests "${qt_test_startup}")
   add_qt_test(QtGui.ResourceRoundTrips GmatQtResourceRoundTripTests "${qt_test_startup}")
   add_qt_test(QtGui.NasaTrackingFileLocations GmatQtNasaTrackingFileTests "${qt_test_startup}")
   foreach(user_body_spk_case Planet Moon Asteroid Comet)
      add_qt_test(QtGui.NasaUserBodySpk${user_body_spk_case} GmatQtNasaUserBodySpkTests "${qt_test_startup}" ${user_body_spk_case})
   endforeach()
   foreach(scientific_file_case Leap Eop Nutation Lsk)
      add_qt_test(QtGui.NasaScientificFile${scientific_file_case} GmatQtNasaScientificFileTests "${qt_test_startup}" ${scientific_file_case})
   endforeach()
   foreach(ephemeris_location_case DE405 Nutation)
      add_qt_test(QtGui.NasaEphemerisLocation${ephemeris_location_case} GmatQtNasaEphemerisLocationTests "${qt_test_startup}" ${ephemeris_location_case})
   endforeach()
   add_qt_test(QtGui.NasaFileOutputPath GmatQtNasaFileOutputTests "${qt_test_startup}")
   foreach(region_zoom_case Region Boundaries Transformed)
      add_qt_test(QtGui.NasaXyRegionZoom${region_zoom_case} GmatQtNasaXyRegionZoomTests "${qt_test_startup}" ${region_zoom_case})
   endforeach()
   add_qt_test(QtGui.NasaCommandSummaryFields GmatQtNasaCommandSummaryTests "${qt_test_startup}")
   add_qt_test(QtGui.NasaSummaryA1 GmatQtNasaSummaryA1Tests "${qt_test_startup}")
   foreach(shape Sphere Earthlike Oblate Southern)
      foreach(source Cartesian SphericalAZFPA SphericalRADEC Planetodetic)
         add_qt_test(QtGui.NasaPlanetodeticConversion${shape}_${source}
            GmatQtNasaPlanetodeticConversionTests "${qt_test_startup}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaPlanetodeticConversionCases.json" "${shape}_${source}")
      endforeach()
   endforeach()
   add_qt_test(QtGui.Inspection GmatQtInspectionTests "${qt_test_startup}")
   add_qt_test(QtGui.KalmanFilter GmatQtKalmanTests "${qt_test_startup}")
   add_qt_test(QtGui.Covariance GmatQtCovarianceTests "${qt_test_startup}")
   add_qt_test(QtGui.ComparisonMalformedFirstCsv GmatQtComparisonTests MalformedFirstCsv)
   add_qt_test(QtGui.Comparison GmatQtComparisonTests "${qt_test_startup}")
   add_qt_test(QtGui.ThrustFiles GmatQtThrustFileTests "${qt_test_startup}")
   add_qt_test(QtGui.ScriptDocuments GmatQtScriptDocumentTests "${qt_test_startup}")
   add_qt_test(QtGui.ScriptEditing GmatQtScriptEditingTests "${qt_test_startup}")
   add_qt_test(QtGui.NasaScriptEditor GmatQtNasaScriptEditorTests "${qt_test_startup}")
   add_qt_test(QtGui.NasaPanelButtons GmatQtNasaPanelButtonsTests "${qt_test_startup}")
   add_qt_test(QtGui.ExternalForces GmatQtExternalForceTests "${qt_test_startup}")
   add_qt_test(QtGui.ExternalModuleSource GmatQtExternalForceTests "${qt_test_startup}" --module-source)
   add_qt_test(QtGui.Polyhedron GmatQtPolyhedronTests "${qt_test_startup}")
   add_qt_test(QtGui.PolyhedronBodySource GmatQtPolyhedronTests "${qt_test_startup}" --body-source)
   add_qt_test(QtGui.PropagationColors GmatQtPropagationColorTests "${qt_test_startup}")
   add_qt_test(QtGui.RuntimeColors GmatQtRuntimeColorTests "${qt_test_startup}")
   add_qt_test(QtGui.GmatCallSyntax GmatQtGmatCallSyntaxTests "${qt_test_startup}")
   add_qt_test(QtGui.FunctionFileNames GmatQtFunctionFileNamesTests "${qt_test_startup}")
   add_qt_test(QtGui.SolverToggle GmatQtSolverToggleTests "${qt_test_startup}")
   add_qt_test(QtGui.OptimizerToggle GmatQtSolverToggleTests "${qt_test_startup}" --optimizer)
   add_qt_test(QtGui.NestedSolverToggle GmatQtSolverToggleTests "${qt_test_startup}" --nested)
   add_qt_test(QtGui.SolverCorrections GmatQtSolverCorrectionTests "${qt_test_startup}")
   add_qt_test(QtGui.GlobalScopes GmatQtGlobalScopeTests "${qt_test_startup}")
   add_qt_test(QtGui.EphemerisToggle GmatQtEphemerisToggleTests "${qt_test_startup}")
   add_qt_test(QtGui.SolverEphemerisToggle GmatQtEphemerisToggleTests "${qt_test_startup}" --solver)
   add_qt_test(QtGui.BinaryEphemerisToggle GmatQtEphemerisToggleTests "${qt_test_startup}" --binary)
   add_qt_test(QtGui.InvalidPlotData GmatQtInvalidPlotDataTests "${qt_test_startup}" "${PROJECT_SOURCE_DIR}/doc/DevelopersDocs/Qt6ParityValidation/binary-ephemeris-toggle-wayland-20261001.SPK.bsp")
   add_qt_test(QtGui.SolverOperands GmatQtSolverOperandTests "${qt_test_startup}")
   add_qt_test(QtGui.NasaMatlabFunctionPaths GmatQtNasaMatlabPathTests "${qt_test_startup}")
   add_qt_test(QtGui.NasaMatlabPathBrowseImport GmatQtNasaMatlabPathTests "${qt_test_startup}" --browse-import)
   add_qt_test(QtGui.Constraints GmatQtConstraintTests "${qt_test_startup}")
   add_qt_test(QtGui.ConstraintDynamicBound GmatQtConstraintTests "${qt_test_startup}" --dynamic-bound)
   add_qt_test(QtGui.SolverModes GmatQtSolverModeTests "${qt_test_startup}")
   add_qt_test(QtGui.DisabledSolverStop GmatQtSolverModeTests "${qt_test_startup}" --disabled-stop)
   add_qt_test(QtGui.DisabledSolverFailure GmatQtSolverModeTests "${qt_test_startup}" --disabled-failure)
   add_qt_test(QtGui.ResourceCategoryMenus GmatQtPluginCreationTests "${qt_test_startup}" --context)
   add_qt_test(QtGui.PluginCreation GmatQtPluginCreationTests "${qt_test_startup}")
   add_qt_test(QtGui.FunctionImport GmatQtPluginCreationTests "${qt_test_startup}" --import)
   add_qt_test(QtGui.PlotImageExport GmatQtPlotImageExportTests "${qt_test_startup}")
   add_qt_test(QtGui.XYExport GmatQtXYExportTests "${qt_test_startup}")
   add_qt_test(QtGui.XYAxes GmatQtXYAxisTests "${qt_test_startup}")
   add_qt_test(QtGui.XYAxesSubunitDPI GmatQtXYAxisTests "${qt_test_startup}")
   set_tests_properties(QtGui.XYAxesSubunitDPI PROPERTIES ENVIRONMENT "QT_SCALE_FACTOR=0.5")
   add_qt_test(QtGui.XYAxesFractionalDPI GmatQtXYAxisTests "${qt_test_startup}")
   set_tests_properties(QtGui.XYAxesFractionalDPI PROPERTIES ENVIRONMENT "QT_SCALE_FACTOR=1.5")
   add_qt_test(QtGui.XYAxesHiDPI GmatQtXYAxisTests "${qt_test_startup}")
   set_tests_properties(QtGui.XYAxesHiDPI PROPERTIES ENVIRONMENT "QT_SCALE_FACTOR=2")
   add_qt_test(QtGui.XYAxesHighScale GmatQtXYAxisTests "${qt_test_startup}")
   set_tests_properties(QtGui.XYAxesHighScale PROPERTIES ENVIRONMENT "QT_SCALE_FACTOR=3")
   set(marker_scale_Half 0.5)
   set(marker_scale_ThreeQuarter 0.75)
   set(marker_scale_One 1)
   set(marker_scale_OneHalf 1.5)
   set(marker_scale_Two 2)
   set(marker_scale_Three 3)
   set(marker_scale_Four 4)
   foreach(marker_profile Half ThreeQuarter One OneHalf Two Three Four)
      foreach(marker_mode RasterXY RasterGround Controls Capture)
         add_qt_test(QtGui.Marker${marker_mode}${marker_profile} GmatQtMarkerRasterTests
            "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/MarkerRasterCases.json" ${marker_mode} ${marker_profile})
         set_tests_properties(QtGui.Marker${marker_mode}${marker_profile} PROPERTIES
            ENVIRONMENT "QT_SCALE_FACTOR=${marker_scale_${marker_profile}};QT_FONT_DPI=96" TIMEOUT 180)
      endforeach()
   endforeach()
   add_qt_test(QtGui.PythonCalls GmatQtPythonCallTests "${qt_test_startup}")
   add_qt_test(QtGui.PythonZeroInputs GmatQtPythonCallTests "${qt_test_startup}" --zero-inputs)
   add_qt_test(QtGui.PythonScalarOutput GmatQtPythonCallTests "${qt_test_startup}" --scalar-output)
   add_qt_test(QtGui.PythonBareCalls GmatQtPythonCallTests "${qt_test_startup}" --bare-inputs)
   add_qt_test(QtGui.TogglePlots GmatQtTogglePlotTests "${qt_test_startup}")
   add_qt_test(QtGui.CompletedDisabledPlots GmatQtTogglePlotTests "${qt_test_startup}" --finish-disabled)
   add_qt_test(QtGui.LivePlotFlush GmatQtTogglePlotTests "${qt_test_startup}" --live-flush)
   add_qt_test(QtGui.PropagationCovariance GmatQtPropagationCovarianceTests "${qt_test_startup}")
   add_qt_test(QtGui.OrbitSetup GmatQtOrbitSetupTests "${qt_test_startup}")
   foreach(tree_menu_case OpenReuse ClosePending Run ShowScript Detail DetailText Expansion Sequence Summary)
      add_qt_test(QtGui.NasaMissionTreeMenu${tree_menu_case} GmatQtNasaMissionTreeMenuTests "${qt_test_startup}" ${tree_menu_case})
   endforeach()
   foreach(function_path_case List Search Duplicate Insert)
      add_qt_test(QtGui.NasaFunctionPath${function_path_case} GmatQtNasaFunctionPathTests "${qt_test_startup}" ${function_path_case})
   endforeach()
   foreach(optimizer_rule_case Unique Multiple Feasible Nonlinear)
      add_qt_test(QtGui.NasaOptimizerRule${optimizer_rule_case} GmatQtNasaOptimizerRuleTests "${qt_test_startup}" ${optimizer_rule_case})
   endforeach()
   add_qt_test(QtGui.NasaMinimizeProperty GmatQtNasaMinimizeParameterTests "${qt_test_startup}")
   add_qt_test(QtGui.NasaAchieveParameter GmatQtNasaAchieveParameterTests "${qt_test_startup}")
   add_qt_test(QtGui.AchieveConstantGoal GmatQtAchieveConstantGoalTests "${qt_test_startup}")
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN AND GMAT_QT_EXTERNAL_PLUGINS MATCHES "libVF13adOptimizer")
      add_test(NAME QtGui.NativeNasaVaryOptimizeProperty COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtNasaVaryOptimizePropertyTests> "${qt_test_startup}")
      set_tests_properties(QtGui.NativeNasaVaryOptimizeProperty PROPERTIES LABELS qt-gui TIMEOUT 180)
   endif()
   add_qt_test(QtGui.NasaVaryParameter GmatQtNasaVaryParameterTests "${qt_test_startup}")
   add_qt_test(QtGui.VaryNumericPicker GmatQtVaryNumericPickerTests "${qt_test_startup}")
   add_qt_test(QtGui.ExactEphemerisPolicy GmatQtExactEphemerisPolicyTests "${qt_test_startup}")
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      foreach(full_grid_case And Or)
         add_test(NAME QtGui.NativeNasaIfElseFullGrid${full_grid_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaIfElseFullGridTests> "${qt_test_startup}" ${full_grid_case})
         set_tests_properties(QtGui.NativeNasaIfElseFullGrid${full_grid_case} PROPERTIES LABELS qt-gui TIMEOUT 180)
      endforeach()
   endif()
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      foreach(maneuver_selection_case Burn Spacecraft)
         add_test(NAME QtGui.NativeNasaManeuverSelection${maneuver_selection_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaManeuverSelectionTests> "${qt_test_startup}" ${maneuver_selection_case})
         set_tests_properties(QtGui.NativeNasaManeuverSelection${maneuver_selection_case} PROPERTIES LABELS qt-gui TIMEOUT 180)
      endforeach()
   endif()
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      add_test(NAME QtGui.NativeNasaVisualSliderCatalogue COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtNasaVisualSliderCatalogueTests> "${qt_test_startup}")
      set_tests_properties(QtGui.NativeNasaVisualSliderCatalogue PROPERTIES LABELS qt-gui TIMEOUT 240)
   endif()
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      foreach(toggle_checkbox_state On Off)
         add_test(NAME QtGui.NativeNasaToggleCheckbox${toggle_checkbox_state} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaToggleCheckboxTests> "${qt_test_startup}" ${toggle_checkbox_state})
         set_tests_properties(QtGui.NativeNasaToggleCheckbox${toggle_checkbox_state} PROPERTIES LABELS qt-gui TIMEOUT 300)
      endforeach()
   endif()
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      file(READ "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFiniteEndContextCases.json" finite_end_context_json)
      string(JSON finite_end_context_count LENGTH "${finite_end_context_json}" cases)
      math(EXPR finite_end_context_last "${finite_end_context_count}-1")
      foreach(finite_end_context_index RANGE 0 ${finite_end_context_last})
         string(JSON finite_end_context_key GET "${finite_end_context_json}" cases ${finite_end_context_index} key)
         add_test(NAME QtGui.NativeNasaFiniteEndContext${finite_end_context_key} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            $<TARGET_FILE:GmatQtNasaFiniteEndContextTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaFiniteEndContextCases.json" ${finite_end_context_key})
         set_tests_properties(QtGui.NativeNasaFiniteEndContext${finite_end_context_key} PROPERTIES LABELS qt-gui TIMEOUT 300)
      endforeach()
   endif()
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      foreach(finite_workflow_command BeginFiniteBurn EndFiniteBurn)
         foreach(finite_workflow_context MissingSpacecraft SwitchTemplate ConfigureAndRun)
            add_test(NAME QtGui.NativeNasaFiniteDefaultWorkflow${finite_workflow_command}${finite_workflow_context} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
               "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
               $<TARGET_FILE:GmatQtNasaFiniteDefaultWorkflowTests> "${qt_test_startup}" ${finite_workflow_command} ${finite_workflow_context})
            set_tests_properties(QtGui.NativeNasaFiniteDefaultWorkflow${finite_workflow_command}${finite_workflow_context} PROPERTIES LABELS qt-gui TIMEOUT 300)
         endforeach()
      endforeach()
   endif()
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      foreach(finite_default_command BeginFiniteBurn EndFiniteBurn)
         foreach(finite_default_context Existing NoBurn NoResources BurnCollision SpacecraftCollision)
            add_test(NAME QtGui.NativeNasaFiniteCommandDefault${finite_default_command}${finite_default_context} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
               "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
               $<TARGET_FILE:GmatQtNasaFiniteCommandDefaultTests> "${qt_test_startup}" ${finite_default_command} ${finite_default_context})
            set_tests_properties(QtGui.NativeNasaFiniteCommandDefault${finite_default_command}${finite_default_context} PROPERTIES LABELS qt-gui TIMEOUT 180)
         endforeach()
      endforeach()
   endif()
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      foreach(finite_field_command BeginFiniteBurn EndFiniteBurn)
         add_test(NAME QtGui.NativeNasaFiniteCommandField${finite_field_command} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            $<TARGET_FILE:GmatQtNasaFiniteCommandFieldTests> "${qt_test_startup}" ${finite_field_command})
         set_tests_properties(QtGui.NativeNasaFiniteCommandField${finite_field_command} PROPERTIES LABELS qt-gui TIMEOUT 240)
      endforeach()
   endif()
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      foreach(picker_drag_command ClearPlot MarkPoint PenUp PenDown)
         add_test(NAME QtGui.NativeNasaPlotPickerDrag${picker_drag_command} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            $<TARGET_FILE:GmatQtNasaPlotPickerDragTests> "${qt_test_startup}" ${picker_drag_command})
         set_tests_properties(QtGui.NativeNasaPlotPickerDrag${picker_drag_command} PROPERTIES LABELS qt-gui TIMEOUT 180)
      endforeach()
   endif()
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      foreach(empty_pen_command PenUp PenDown)
         add_test(NAME QtGui.NativeNasaPenNoResources${empty_pen_command} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            $<TARGET_FILE:GmatQtNasaPenNoResourcesTests> "${qt_test_startup}" ${empty_pen_command})
         set_tests_properties(QtGui.NativeNasaPenNoResources${empty_pen_command} PROPERTIES LABELS qt-gui TIMEOUT 180)
      endforeach()
   endif()
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      foreach(pen_field_command PenUp PenDown)
         add_test(NAME QtGui.NativeNasaPlotFieldControl${pen_field_command} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            $<TARGET_FILE:GmatQtNasaPenFieldControlTests> "${qt_test_startup}" ${pen_field_command})
         set_tests_properties(QtGui.NativeNasaPlotFieldControl${pen_field_command} PROPERTIES LABELS qt-gui TIMEOUT 300)
      endforeach()
      foreach(plot_field_command ClearPlot MarkPoint)
         add_test(NAME QtGui.NativeNasaPlotFieldControl${plot_field_command} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            $<TARGET_FILE:GmatQtNasaPlotFieldControlTests> "${qt_test_startup}" ${plot_field_command})
         set_tests_properties(QtGui.NativeNasaPlotFieldControl${plot_field_command} PROPERTIES LABELS qt-gui TIMEOUT 300)
      endforeach()
   endif()
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      foreach(typed_recovery_type GroundStation Barycenter ReportFile)
         foreach(typed_recovery_operation Create Clone Rename)
            add_test(NAME QtGui.NativeNasaTypedNameRecovery${typed_recovery_type}${typed_recovery_operation} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
               "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
               $<TARGET_FILE:GmatQtNasaTypedNameRecoveryTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaTypedResourceNameCases.json" ${typed_recovery_type}${typed_recovery_operation})
            set_tests_properties(QtGui.NativeNasaTypedNameRecovery${typed_recovery_type}${typed_recovery_operation} PROPERTIES LABELS qt-gui TIMEOUT 180)
         endforeach()
      endforeach()
      foreach(typed_name_type GroundStation Barycenter ReportFile)
         foreach(typed_name_operation Create Clone Rename)
            add_test(NAME QtGui.NativeNasaTypedResourceName${typed_name_type}${typed_name_operation} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
               "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
               $<TARGET_FILE:GmatQtNasaTypedResourceNameTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaTypedResourceNameCases.json" ${typed_name_type}${typed_name_operation})
            set_tests_properties(QtGui.NativeNasaTypedResourceName${typed_name_type}${typed_name_operation} PROPERTIES LABELS qt-gui TIMEOUT 180)
         endforeach()
      endforeach()
      foreach(solver_parent Target Optimize)
         foreach(solver_child Target Optimize For If IfElse While)
            foreach(solver_position Append EndBefore)
               add_test(NAME QtGui.NativeNasaSolverParent${solver_parent}${solver_child}${solver_position} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
                  "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
                  $<TARGET_FILE:GmatQtNasaSolverParentTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSolverParentCases.json" ${solver_parent}${solver_child}${solver_position})
               set_tests_properties(QtGui.NativeNasaSolverParent${solver_parent}${solver_child}${solver_position} PROPERTIES LABELS qt-gui TIMEOUT 180)
            endforeach()
         endforeach()
      endforeach()
      foreach(body_parent_case EarthToMoon JupiterToMoon LunaToMoon MarsToMoon MercuryToMoon NeptuneToMoon PlutoToMoon SaturnToMoon UranusToMoon VenusToMoon SunToPlanet SunToAsteroid SunToComet UserPlanetToMoon UserMoonToMoon UserCometToComet UserAsteroidToAsteroid)
         add_test(NAME QtGui.NativeNasaBodyParentCreation${body_parent_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
            $<TARGET_FILE:GmatQtNasaBodyParentCreationTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaBodyParentCreationCases.json" ${body_parent_case})
         set_tests_properties(QtGui.NativeNasaBodyParentCreation${body_parent_case} PROPERTIES LABELS qt-gui TIMEOUT 180)
      endforeach()
   endif()
   foreach(control_logic_case IfEq IfNe IfLt IfLe IfGt IfGe IfAnd IfOr
         WhileEq WhileNe WhileLt WhileLe WhileGt WhileGe WhileAnd WhileOr
         ForLiteral ForVariable ForArray ForProperty ForEmpty)
      add_qt_test(QtGui.NasaControlLogic${control_logic_case} GmatQtNasaControlLogicTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaControlLogicCases.json" ${control_logic_case})
   endforeach()
   foreach(control_boundary_case IfMixedAndOr IfMixedOrAnd WhileMixedAndOr WhileMixedOrAnd
         IfInvalid WhileInvalid ForZero ForChangingBounds)
      add_qt_test(QtGui.NasaControlBoundary${control_boundary_case} GmatQtNasaControlBoundaryTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaControlBoundaryCases.json" ${control_boundary_case})
   endforeach()
   foreach(script_event_case If IfElse For While Target Optimize)
      add_qt_test(QtGui.NasaScriptEvent${script_event_case} GmatQtNasaScriptEventTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaScriptEventCases.json" ${script_event_case})
   endforeach()
   foreach(script_event_command Propagate Maneuver BeginFiniteBurn EndFiniteBurn Save Report Global Toggle NonlinearConstraint)
      add_qt_test(QtGui.NasaScriptEventCommand${script_event_command} GmatQtNasaScriptEventCommandTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/mission-command-names/${script_event_command}.json" ${script_event_command})
   endforeach()
   foreach(script_event_extra SaveMissionTerminal SaveMissionNested SaveMissionFollowedInside SaveMissionFollowedOutside
         SaveMissionBranch SaveMissionFunction NestedEvent Stop ClearPlot PenUp PenDown MarkPoint Write CommandEcho
         CallBuiltinGmatFunction CallGmatFunction CallPythonFunction UpdateDynamicData)
      add_qt_test(QtGui.NasaScriptEventExtra${script_event_extra} GmatQtNasaScriptEventCommandTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/script-event-commands/${script_event_extra}.json" ${script_event_extra})
   endforeach()
   add_test(NAME QtAcceptance.NavigationHistorySelection COMMAND GmatNavigationHistorySelectionTests)
   set_tests_properties(QtAcceptance.NavigationHistorySelection PROPERTIES LABELS "qt-support;navigation" TIMEOUT 30)
   foreach(history_case NestedIf Else SkippedMatching FutureSkipped WrongNamed)
      add_qt_test(QtGui.NasaNavigationHistory${history_case} GmatQtNasaScriptEventCommandTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/navigation-history/${history_case}.json" Navigation)
   endforeach()
   foreach(script_event_backend Set FileThrust FindEvents Navigation)
      add_qt_test(QtGui.NasaScriptEventBackend${script_event_backend} GmatQtNasaScriptEventCommandTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/script-event-backends/${script_event_backend}.json" ${script_event_backend})
   endforeach()
   foreach(script_event_marker NoOp BeginMissionSequence PrepareMissionSequence Create)
      add_qt_test(QtGui.NasaScriptEventMarker${script_event_marker} GmatQtNasaScriptEventCommandTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/script-event-markers/${script_event_marker}.json" ${script_event_marker})
   endforeach()
   foreach(script_event_starter BeginMissionSequence PrepareMissionSequence)
      add_qt_test(QtGui.NasaScriptEventStarter${script_event_starter} GmatQtNasaScriptEventCommandTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/script-event-starters/${script_event_starter}.json" ${script_event_starter})
   endforeach()
   set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveResourceCases.json")
   file(READ "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveResourceCases.json" save_resource_json)
   string(JSON save_resource_count LENGTH "${save_resource_json}" cases)
   math(EXPR save_resource_last "${save_resource_count}-1")
   foreach(save_resource_index RANGE 0 ${save_resource_last})
      string(JSON save_resource_key GET "${save_resource_json}" cases ${save_resource_index} key)
      add_qt_test(QtGui.NasaSaveResource${save_resource_key} GmatQtNasaSaveResourceTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveResourceCases.json" ${save_resource_key})
   endforeach()
   set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveSupportCases.json")
   file(READ "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveSupportCases.json" save_support_json)
   string(JSON save_support_count LENGTH "${save_support_json}" cases)
   math(EXPR save_support_last "${save_support_count}-1")
   foreach(save_support_index RANGE 0 ${save_support_last})
      string(JSON save_support_key GET "${save_support_json}" cases ${save_support_index} key)
      add_qt_test(QtGui.NasaSaveSupport${save_support_key} GmatQtNasaSaveResourceTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveSupportCases.json" ${save_support_key})
   endforeach()
   set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveAncillaryCases.json")
   file(READ "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveAncillaryCases.json" save_ancillary_json)
   string(JSON save_ancillary_count LENGTH "${save_ancillary_json}" cases)
   math(EXPR save_ancillary_last "${save_ancillary_count}-1")
   foreach(save_ancillary_index RANGE 0 ${save_ancillary_last})
      string(JSON save_ancillary_key GET "${save_ancillary_json}" cases ${save_ancillary_index} key)
      add_qt_test(QtGui.NasaSaveAncillary${save_ancillary_key} GmatQtNasaSaveResourceTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveAncillaryCases.json" ${save_ancillary_key})
   endforeach()
   set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveBodyCases.json")
   file(READ "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveBodyCases.json" save_body_json)
   string(JSON save_body_count LENGTH "${save_body_json}" cases)
   math(EXPR save_body_last "${save_body_count}-1")
   foreach(save_body_index RANGE 0 ${save_body_last})
      string(JSON save_body_key GET "${save_body_json}" cases ${save_body_index} key)
      add_qt_test(QtGui.NasaSaveBody${save_body_key} GmatQtNasaSaveResourceTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveBodyCases.json" ${save_body_key})
   endforeach()
   set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveCatalogueCases.json")
   file(READ "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveCatalogueCases.json" save_catalogue_json)
   string(JSON save_catalogue_count LENGTH "${save_catalogue_json}" cases)
   math(EXPR save_catalogue_last "${save_catalogue_count}-1")
   foreach(save_catalogue_index RANGE 0 ${save_catalogue_last})
      string(JSON save_catalogue_key GET "${save_catalogue_json}" cases ${save_catalogue_index} key)
      add_qt_test(QtGui.NasaSaveCatalogue${save_catalogue_key} GmatQtNasaSaveResourceTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveCatalogueCases.json" ${save_catalogue_key})
   endforeach()
   set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveModeCases.json")
   file(READ "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveModeCases.json" save_mode_json)
   string(JSON save_mode_count LENGTH "${save_mode_json}" cases)
   math(EXPR save_mode_last "${save_mode_count}-1")
   foreach(save_mode_index RANGE 0 ${save_mode_last})
      string(JSON save_mode_key GET "${save_mode_json}" cases ${save_mode_index} key)
      add_qt_test(QtGui.NasaSaveMode${save_mode_key} GmatQtNasaSaveResourceTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveModeCases.json" ${save_mode_key})
   endforeach()
   set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveForceCases.json")
   file(READ "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveForceCases.json" save_force_json)
   string(JSON save_force_count LENGTH "${save_force_json}" cases)
   math(EXPR save_force_last "${save_force_count}-1")
   foreach(save_force_index RANGE 0 ${save_force_last})
      string(JSON save_force_key GET "${save_force_json}" cases ${save_force_index} key)
      add_qt_test(QtGui.NasaSaveForce${save_force_key} GmatQtNasaSaveResourceTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveForceCases.json" ${save_force_key})
   endforeach()
   set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveAttitudeCases.json")
   file(READ "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveAttitudeCases.json" save_attitude_json)
   string(JSON save_attitude_count LENGTH "${save_attitude_json}" cases)
   math(EXPR save_attitude_last "${save_attitude_count}-1")
   foreach(save_attitude_index RANGE 0 ${save_attitude_last})
      string(JSON save_attitude_key GET "${save_attitude_json}" cases ${save_attitude_index} key)
      add_qt_test(QtGui.NasaSaveAttitude${save_attitude_key} GmatQtNasaSaveResourceTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveAttitudeCases.json" ${save_attitude_key})
   endforeach()
   set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveFileAttitudeCases.json")
   file(READ "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveFileAttitudeCases.json" save_file_attitude_json)
   string(JSON save_file_attitude_count LENGTH "${save_file_attitude_json}" cases)
   math(EXPR save_file_attitude_last "${save_file_attitude_count}-1")
   foreach(save_file_attitude_index RANGE 0 ${save_file_attitude_last})
      string(JSON save_file_attitude_key GET "${save_file_attitude_json}" cases ${save_file_attitude_index} key)
      add_qt_test(QtGui.NasaSaveFileAttitude${save_file_attitude_key} GmatQtNasaSaveResourceTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveFileAttitudeCases.json" ${save_file_attitude_key})
   endforeach()
   set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveOrbitCases.json")
   file(READ "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveOrbitCases.json" save_orbit_json)
   string(JSON save_orbit_count LENGTH "${save_orbit_json}" cases)
   math(EXPR save_orbit_last "${save_orbit_count}-1")
   foreach(save_orbit_index RANGE 0 ${save_orbit_last})
      string(JSON save_orbit_key GET "${save_orbit_json}" cases ${save_orbit_index} key)
      add_qt_test(QtGui.NasaSaveOrbit${save_orbit_key} GmatQtNasaSaveResourceTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveOrbitCases.json" ${save_orbit_key})
   endforeach()
   set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveOrbitModeCases.json")
   file(READ "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveOrbitModeCases.json" save_orbit_mode_json)
   string(JSON save_orbit_mode_count LENGTH "${save_orbit_mode_json}" cases)
   math(EXPR save_orbit_mode_last "${save_orbit_mode_count}-1")
   foreach(save_orbit_mode_index RANGE 0 ${save_orbit_mode_last})
      string(JSON save_orbit_mode_key GET "${save_orbit_mode_json}" cases ${save_orbit_mode_index} key)
      add_qt_test(QtGui.NasaSaveOrbitMode${save_orbit_mode_key} GmatQtNasaSaveResourceTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveOrbitModeCases.json" ${save_orbit_mode_key})
   endforeach()
   set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveFixedOffsetCases.json")
   file(READ "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveFixedOffsetCases.json" save_fixed_offset_json)
   string(JSON save_fixed_offset_count LENGTH "${save_fixed_offset_json}" cases)
   math(EXPR save_fixed_offset_last "${save_fixed_offset_count}-1")
   foreach(save_fixed_offset_index RANGE 0 ${save_fixed_offset_last})
      string(JSON save_fixed_offset_key GET "${save_fixed_offset_json}" cases ${save_fixed_offset_index} key)
      add_qt_test(QtGui.NasaSaveFixedOffset${save_fixed_offset_key} GmatQtNasaSaveResourceTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveFixedOffsetCases.json" ${save_fixed_offset_key})
   endforeach()
   add_qt_test(QtGui.NasaSaveForceConsumerCombinedNRL GmatQtNasaSaveForceConsumerTests
      "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveForceConsumerCases.json" CombinedNRL)
   add_test(NAME QtGui.SaveSubscriberNativeCopyPath COMMAND $<TARGET_FILE:GmatSaveSubscriberNativeTests>
      "${qt_test_startup}" "${CMAKE_CURRENT_BINARY_DIR}/save-subscriber-native-output")
   set_tests_properties(QtGui.SaveSubscriberNativeCopyPath PROPERTIES
      LABELS "qt-acceptance-support" TIMEOUT 30 RESOURCE_LOCK gmat_qt_engine)
   set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveReadonlyInitializationCases.json")
   file(READ "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveReadonlyInitializationCases.json" save_readonly_json)
   string(JSON save_readonly_count LENGTH "${save_readonly_json}" cases)
   math(EXPR save_readonly_last "${save_readonly_count}-1")
   foreach(save_readonly_index RANGE 0 ${save_readonly_last})
      string(JSON save_readonly_key GET "${save_readonly_json}" cases ${save_readonly_index} key)
      add_qt_test(QtGui.NasaSaveReadonlyInit${save_readonly_key} GmatQtNasaSaveReadonlyInitializationTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveReadonlyInitializationCases.json" ${save_readonly_key})
   endforeach()
   foreach(save_attachment_case Properties Parameters ChemicalAttached ExplicitAttached SharedAttached SharedDivergent)
      add_qt_test(QtGui.NasaSaveAttachment${save_attachment_case} GmatQtNasaSaveAttachmentTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveAttachmentCases.json" ${save_attachment_case})
   endforeach()
   foreach(save_legacy_family Resource Support Ancillary Body Catalogue Mode Force Attitude FileAttitude Orbit OrbitMode FixedOffset)
      set(save_legacy_cases "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSave${save_legacy_family}Cases.json")
      file(READ "${save_legacy_cases}" save_legacy_json)
      string(JSON save_legacy_count LENGTH "${save_legacy_json}" cases)
      math(EXPR save_legacy_last "${save_legacy_count}-1")
      foreach(save_legacy_index RANGE 0 ${save_legacy_last})
         string(JSON save_legacy_key GET "${save_legacy_json}" cases ${save_legacy_index} key)
         add_qt_test(QtGui.SaveLegacy${save_legacy_family}${save_legacy_key} GmatQtSaveLegacyResourceTests
            "${qt_test_startup}" "${save_legacy_cases}" ${save_legacy_key})
      endforeach()
   endforeach()
   file(READ "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveReadonlyInitializationCases.json" save_legacy_readonly_json)
   string(JSON save_legacy_readonly_count LENGTH "${save_legacy_readonly_json}" cases)
   math(EXPR save_legacy_readonly_last "${save_legacy_readonly_count}-1")
   foreach(save_legacy_index RANGE 0 ${save_legacy_readonly_last})
      string(JSON save_legacy_key GET "${save_legacy_readonly_json}" cases ${save_legacy_index} key)
      add_qt_test(QtGui.SaveLegacyReadonly${save_legacy_key} GmatQtSaveLegacyReadonlyTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveReadonlyInitializationCases.json" ${save_legacy_key})
   endforeach()
   foreach(save_missing_key MissingCoordinateSystemFixed MissingGmatFunction)
      add_qt_test(QtGui.SaveMissingConsumer${save_missing_key} GmatQtSaveLegacyReadonlyTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/SaveMissingReadonlyConsumerCases.json" ${save_missing_key})
   endforeach()
   foreach(save_missing_key MissingThrustSegment MissingRegionFile)
      add_qt_test(QtGui.SaveMissingConsumer${save_missing_key} GmatQtSaveLegacyReadonlyTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/SaveMissingReadonlyConsumerFollowupCases.json" ${save_missing_key})
   endforeach()
   foreach(save_power_key AttachedNuclearPowerSystem AttachedSolarPowerSystem)
      add_qt_test(QtGui.SaveMissingConsumer${save_power_key} GmatQtSaveAttachedPowerConsumerTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/SaveAttachedPowerConsumerCases.json" ${save_power_key})
   endforeach()
   add_qt_test(QtGui.SaveMissingConsumerFileInterfaceReader GmatQtSaveLegacyReadonlyTests
      "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/SaveFileInterfaceConsumerCases.json" MissingFileInterfaceReader)
   add_qt_test(QtGui.SaveMissingConsumerPolyhedralForce GmatQtSaveLegacyReadonlyTests
      "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/SavePolyhedralConsumerCases.json" MissingPolyhedralForce)
   add_qt_test(QtGui.SaveLegacyOrbitViewColorOwner GmatQtSaveLegacyResourceTests
      "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/SaveOrbitViewColorOwnerCase.json" OrbitViewColorOwner)
   foreach(save_plate_key StandalonePlate AttachedPlate)
      add_qt_test(QtGui.SaveLegacy${save_plate_key} GmatQtSaveLegacyResourceTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/SavePlateConsumerTypedCases.json" ${save_plate_key})
   endforeach()
   foreach(save_named_family NamedResourceFinal NamedForceConfiguration)
      if(save_named_family STREQUAL "NamedForceConfiguration")
         set(save_named_target GmatQtSaveLegacyNamedForceTests)
      else()
         set(save_named_target GmatQtSaveLegacyResourceTests)
      endif()
      set(save_named_cases "${CMAKE_CURRENT_SOURCE_DIR}/tests/Save${save_named_family}Cases.json")
      set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${save_named_cases}")
      file(READ "${save_named_cases}" save_named_json)
      string(JSON save_named_count LENGTH "${save_named_json}" cases)
      math(EXPR save_named_last "${save_named_count}-1")
      foreach(save_named_index RANGE 0 ${save_named_last})
         string(JSON save_named_key GET "${save_named_json}" cases ${save_named_index} key)
         add_qt_test(QtGui.SaveLegacyNamed${save_named_key} ${save_named_target}
            "${qt_test_startup}" "${save_named_cases}" ${save_named_key})
      endforeach()
   endforeach()
   add_qt_test(QtGui.SaveNamedResourceEligibility GmatSaveNamedResourceEligibilityTests
      "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/SaveNamedResourceEligibilityCase.json" NamedCandidates)
   set_tests_properties(QtGui.SaveNamedResourceEligibility PROPERTIES
      LABELS "qt-acceptance-support" TIMEOUT 30 RESOURCE_LOCK gmat_qt_engine)
   foreach(save_legacy_attachment Properties Parameters ChemicalAttached ExplicitAttached SharedAttached SharedDivergent)
      add_qt_test(QtGui.SaveLegacyAttachment${save_legacy_attachment} GmatQtSaveLegacyAttachmentTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveAttachmentCases.json" ${save_legacy_attachment})
   endforeach()
   foreach(save_matlab_resource Fmincon MatlabFunction)
      add_qt_test(QtGui.SaveMatlabResource${save_matlab_resource} GmatQtSaveLegacyResourceTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/SaveMatlabResourceCases.json" ${save_matlab_resource})
   endforeach()
   foreach(save_snapshot_case TableAppearance StringBytes)
      add_qt_test(QtGui.SaveSnapshotSupplementary${save_snapshot_case} GmatQtSaveLegacyResourceTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/SaveSnapshotSupplementaryCases.json" ${save_snapshot_case})
   endforeach()
   add_qt_test(QtGui.SaveLegacyForceConsumerCombinedNRL GmatQtSaveLegacyForceConsumerTests
      "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaSaveForceConsumerCases.json" CombinedNRL)

   foreach(propagation_stop_case GoalVariable GoalArray GoalProperty FirstStepRepeat FirstStepBeforeRoot StopTop StopLoop StopTarget)
      add_qt_test(QtGui.NasaPropagationStop${propagation_stop_case} GmatQtNasaPropagationStopTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaPropagationStopCases.json" ${propagation_stop_case})
   endforeach()
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      foreach(propagation_stop_case GoalVariable GoalArray GoalProperty FirstStepRepeat FirstStepBeforeRoot StopTop StopLoop StopTarget)
         add_test(NAME QtGui.NativeNasaPropagationStop${propagation_stop_case}
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
               "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
               $<TARGET_FILE:GmatQtNasaPropagationStopTests> "${qt_test_startup}"
               "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaPropagationStopCases.json" ${propagation_stop_case})
         set_tests_properties(QtGui.NativeNasaPropagationStop${propagation_stop_case} PROPERTIES
            LABELS "qt-gui;qt-propagation-precision" TIMEOUT 180 RESOURCE_LOCK gmat_qt_engine)
      endforeach()
   endif()
   foreach(assignment_validation_case RealTypeGuard StringTypeGuard ArrayShapeGuard ArrayScalarBoundary InlineUserFunction)
      add_qt_test(QtGui.NasaAssignmentValidation${assignment_validation_case} GmatQtNasaAssignmentTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaAssignmentValidationCases.json" ${assignment_validation_case})
   endforeach()
   add_qt_test(QtGui.SolverPlots GmatQtSolverPlotTests "${qt_test_startup}")
   add_qt_test(QtGui.OptimizerPlots GmatQtSolverPlotTests "${qt_test_startup}" --optimizer)
   add_qt_test(QtGui.NestedSolverPlots GmatQtSolverPlotTests "${qt_test_startup}" --nested)
   add_qt_test(QtGui.NestedSolverCleanup GmatQtSolverPlotTests "${qt_test_startup}" --nested-cleanup)
   foreach(function_editor_control_case Lines GoTo Search)
      add_qt_test(QtGui.NasaFunctionEditorControl${function_editor_control_case} GmatQtNasaFunctionEditorControlTests "${qt_test_startup}" ${function_editor_control_case})
   endforeach()
   add_qt_test(QtGui.NasaSyntaxColor GmatQtNasaSyntaxColorTests "${qt_test_startup}")
   add_qt_test(QtGui.NasaSyntaxColorFunction GmatQtNasaSyntaxColorTests "${qt_test_startup}" --function)
   add_qt_test(QtGui.NasaEditorSearch GmatQtNasaEditorSearchTests "${qt_test_startup}")
   foreach(plot_command_result_case PenXY PenOrbitGround ClearXY)
      add_qt_test(QtGui.NasaPlotCommandResult${plot_command_result_case} GmatQtNasaPlotCommandResultTests "${qt_test_startup}" ${plot_command_result_case})
   endforeach()
   foreach(plot_presentation_case EpochOrbit EpochGround HoverBase HoverResize HoverPanZoom OrbitPointer)
      add_qt_test(QtGui.NasaPlotPresentation${plot_presentation_case} GmatQtNasaPlotPresentationTests "${qt_test_startup}" ${plot_presentation_case})
   endforeach()
   foreach(toolbar_case Clipboard NewBlank Open Save Default CloseCurrent CloseAll About Wiki RunControl)
      add_qt_test(QtGui.NasaToolbar${toolbar_case} GmatQtNasaToolbarTests "${qt_test_startup}" ${toolbar_case})
   endforeach()
   foreach(window_menu_case TileVertical TileHorizontal Cascade Next Previous CloseCurrent CloseAll DirtyCloseCurrent DirtyCloseAll)
      add_qt_test(QtGui.NasaWindowMenu${window_menu_case} GmatQtNasaWindowMenuTests "${qt_test_startup}" ${window_menu_case})
   endforeach()
   add_qt_test(QtGui.Desktop GmatQtDesktopTests "${qt_test_startup}")
   add_qt_test(QtGui.Help GmatQtHelpTests "${qt_test_startup}")
   add_qt_test(QtGui.HelpAttachments GmatQtHelpAttachmentTests)
   add_qt_test(QtGui.FolderRunLaterBaseline GmatQtFolderRunTests "${qt_test_startup}" LaterBaseline)
   add_qt_test(QtGui.FolderRunSummaryOem GmatQtFolderRunTests "${qt_test_startup}" SummaryOem)
   add_qt_test(QtGui.FolderRun GmatQtFolderRunTests "${qt_test_startup}")
   add_qt_test(QtGui.MissionNavigation GmatQtMissionNavigationTests "${qt_test_startup}")
   add_qt_test(QtGui.Welcome GmatQtWelcomeTests "${qt_test_startup}")
   add_qt_test(QtGui.ParameterSelection GmatQtParameterSelectionTests "${qt_test_startup}")
   add_qt_test(QtGui.Debugger GmatQtDebuggerTests "${qt_test_startup}")
   add_qt_test(QtGui.SpiceDiagnostics GmatQtSpiceDiagnosticTests "${qt_test_startup}")
   add_qt_test(QtGui.PlotSetup GmatQtPlotSetupTests "${qt_test_startup}")
   add_qt_test(QtGui.Plots GmatQtPlotTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/plots.script")
   add_qt_test(QtGui.GroundTrackLayout GmatQtGroundTrackLayoutTests)
   add_qt_test(QtGui.GroundTrackAxisLabels GmatQtGroundTrackAxisLabelTests)
   add_qt_test(QtGui.GroundTrackRegionZoom GmatQtGroundTrackRegionZoomTests)
   add_qt_test(QtGui.GroundMapOverlays GmatQtGroundMapOverlayTests)
   add_qt_test(QtGui.PlacePicker GmatQtPlacePickerTests "${qt_test_startup}")
   add_qt_test(QtGui.SatelliteImportMultipleKvn GmatQtSatelliteImportTests "${qt_test_startup}" MultipleKvnRecords)
   add_qt_test(QtGui.SatelliteImport GmatQtSatelliteImportTests "${qt_test_startup}")
   add_qt_test(QtGui.SummaryScroll GmatQtSummaryDragTests summary)
   add_qt_test(QtGui.OrbitDragDirection GmatQtSummaryDragTests drag)
   foreach(satellite_workflow assignments accessible nested stopped new none raw epoch-guard elements)
      add_qt_test(QtGui.SatelliteWorkflow.${satellite_workflow} GmatQtSatelliteWorkflowTests "${qt_test_startup}" "${satellite_workflow}")
      set_tests_properties(QtGui.SatelliteWorkflow.${satellite_workflow} PROPERTIES TIMEOUT 60)
   endforeach()
   add_qt_test(QtGui.SatelliteCatalogHistoryExpiry GmatQtSatelliteCatalogTests HistoryExpiry)
   add_qt_test(QtGui.SatelliteCatalog GmatQtSatelliteCatalogTests)
   add_qt_test(QtGui.SpaceTrackAccount GmatQtSpaceTrackAccountTests session)
   add_qt_test(QtGui.NavigationTree GmatQtNavigationTreeTests)
   add_qt_test(QtGui.WorkspaceNavigation GmatQtWorkspaceNavigationTests "${qt_test_startup}")
   add_qt_test(QtGui.UxReviewFixes GmatQtUxReviewFixesTests "${qt_test_startup}")
   add_qt_test(QtGui.WindowControlContrast GmatQtWindowControlContrastTests)
   add_qt_test(QtGui.ContextCopy GmatQtContextCopyTests "${qt_test_startup}")
   add_qt_test(QtGui.ClipboardPaste GmatQtClipboardPasteTests "${qt_test_startup}")
   add_qt_test(QtGui.PlotToolbar GmatQtPlotToolbarTests "${qt_test_startup}")
   add_qt_test(QtGui.PlotsHiDPI GmatQtPlotTests "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/plots.script")
   set_tests_properties(QtGui.PlotsHiDPI PROPERTIES ENVIRONMENT "QT_SCALE_FACTOR=2")
   add_test(NAME QtGui.Launch COMMAND "${Python3_EXECUTABLE}" "${qt_test_runner}"
      "$<TARGET_FILE_DIR:GmatQt>" "$<TARGET_FILE_DIR:Qt6::Core>"
      "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/LaunchTests.py"
      $<TARGET_FILE:GmatQt> "${CMAKE_CURRENT_SOURCE_DIR}/tests/propagate.script")
   set_tests_properties(QtGui.Launch PROPERTIES LABELS qt-gui TIMEOUT 150 RESOURCE_LOCK gmat_qt_engine)
   add_custom_target(check-qt
      COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure -C $<CONFIG> -L qt-gui
      WORKING_DIRECTORY "${CMAKE_BINARY_DIR}"
      DEPENDS GmatQt GmatQtWindowTests GmatQtFileTests GmatQtWorkflowTests GmatQtMissionTests GmatQtPlotTests GmatQtOrbitRendererTests GmatQtCompatibilityTests GmatQtAtmosphereTests GmatQtStationTests GmatQtEventLocatorTests GmatQtPlotSetupTests GmatQtOrbitSetupTests GmatQtThrusterTests GmatQtBurnTests GmatQtEphemerisTests GmatQtDynamicDataTests GmatQtCalculatedPointTests GmatQtDataInterfaceTests GmatQtEstimationTests GmatQtComparisonTests GmatQtThrustFileTests GmatQtScriptEditingTests GmatQtExternalForceTests GmatQtPolyhedronTests
      USES_TERMINAL VERBATIM)
   add_dependencies(check-qt GmatQtImplementationVerificationTests)
   add_dependencies(check-qt GmatQtRemainingImplementationVerificationTests)
   add_dependencies(check-qt GmatQtFunctionCommandPolicyTests)
   add_dependencies(check-qt GmatQtFunctionBackendCommandTests)
   add_dependencies(check-qt GmatQtFunctionGlobalStoreLifetimeTests)
   add_dependencies(check-qt GmatQtModelDrawingBackendTests GmatQtModelDrawingEditorTests GmatQtModelDrawingRuntimeTests GmatQtModelDrawingRenderingTests)
   add_dependencies(check-qt GmatQtPlaybackOptionsBackendTests GmatQtPlaybackOptionsEditorTests GmatQtPlaybackOptionsRuntimeTests GmatQtSimulationClockTests GmatQtEpochPlaybackTests GmatQtEpochPlaybackRenderingTests GmatQtClockArcCaptureTests)
   add_dependencies(check-qt GmatQtStarOptionsBackendTests GmatQtStarOptionsEditorTests GmatQtStarStyleRenderingTests)
   add_dependencies(check-qt GmatQtSolarCoefficientUnitTests)
   add_dependencies(check-qt GmatQtMessageWindowMetadataTests)
   add_dependencies(check-qt GmatQtNativeVectorRenderingTests GmatQtSensorMaskBackendTests GmatQtSensorMaskEditorTests GmatQtSensorMaskRenderingTests GmatQtSensorMaskUnitTests GmatQtPlotCaptionLifecycleTests)
   add_dependencies(check-qt GmatQtPythonPathTests GmatQtFileThrustCardinalityTests GmatQtCameraResetTests GmatQtPropagationSingleStepTests GmatQtWhileTemplateTests)
   add_dependencies(check-qt GmatQtKalmanTests GmatQtInspectionTests GmatQtParameterTests GmatQtPathTests GmatQtSolarSystemTests GmatQtCelestialBodyTests)
   add_dependencies(check-qt GmatQtCovarianceTests GmatQtForceSourceTests GmatQtForceSelectorTests GmatQtGravityBodyTests)
   add_dependencies(check-qt GmatQtMarsGravityTests GmatQtImplicitGravityTests)
   add_dependencies(check-qt GmatQtEventLocatorCreationTests GmatQtRegionTests GmatQtCustomFovControlsTests GmatQtCustomFovPathsTests)
   add_dependencies(check-qt GmatQtOwnedPlotBatchTests)
   add_dependencies(check-qt GmatQtBulirschControlsTests)
   add_dependencies(check-qt GmatQtPropagationColorTests)
   add_dependencies(check-qt GmatQtRuntimeColorTests GmatQtTogglePlotTests GmatQtPythonCallTests GmatQtXYAxisTests GmatQtXYExportTests GmatQtPlotImageExportTests GmatQtPluginCreationTests GmatQtSolverToggleTests GmatQtFunctionFileNamesTests GmatQtGmatCallSyntaxTests)
   add_dependencies(check-qt GmatQtPropagationCovarianceTests)
   add_dependencies(check-qt GmatQtResourceRoundTripTests GmatQtScriptDocumentTests)
   add_dependencies(check-qt GmatQtSolverPlotTests GmatQtMixedSolverScopeTests GmatQtTreeActivationTests)
   add_dependencies(check-qt GmatQtSatelliteWorkflowTests)
   add_dependencies(check-qt GmatQtSummaryDragTests)
   add_dependencies(check-qt GmatQtSolverCorrectionTests)
   add_dependencies(check-qt GmatQtSolverModeTests GmatQtConstraintTests GmatQtSolverOperandTests GmatQtGlobalScopeTests)
   add_dependencies(check-qt GmatQtEphemerisToggleTests GmatQtInvalidPlotDataTests)
   add_dependencies(check-qt GmatQtReceiverErrorModelTests)
   add_dependencies(check-qt GmatQtLastNSolverTests GmatQtCoordinateLabelTests)
   add_dependencies(check-qt GmatQtTransmitterSolveForTests)
   add_dependencies(check-qt GmatQtResourceCreationHelpTests GmatQtOpenFramesCameraAliasTests GmatQtSearchRoutingTests GmatQtReportSearchOptionTests GmatQtOrbitDataAvailabilityTests GmatQtSegmentArcTests GmatQtSegmentLabelTests GmatQtSegmentCameraTests GmatQtConvertedVisibilityTests)
   add_dependencies(check-qt GmatQtUnplottedBodyCameraTests GmatQtOpenFramesVectorTests GmatQtStringArrayDispatchTests)
   add_dependencies(check-qt GmatQtDesktopTests)
   add_dependencies(check-qt GmatQtHelpTests GmatQtHelpAttachmentTests)
   add_dependencies(check-qt GmatQtFolderRunTests GmatOemSegmentCoverageTests)
   add_dependencies(check-qt GmatQtMissionNavigationTests)
   add_dependencies(check-qt GmatQtWelcomeTests)
   add_dependencies(check-qt GmatQtParameterSelectionTests)
   add_dependencies(check-qt GmatQtDebuggerTests)
   add_dependencies(check-qt GmatQtSharedPlaybackTests GmatQtInterpolatedPlaybackTests GmatQtObjectAxesTests GmatQtObjectGuidesTests)
   add_dependencies(check-qt GmatQtSkyControlsTests)
   add_dependencies(check-qt GmatQtResourceCreationDefaultsTests GmatQtOrbitViewCreationDefaultsTests)
   add_dependencies(check-qt GmatQtUnifiedResourceTests GmatQtResourceVisibilityTests)
   add_dependencies(check-qt GmatQtCoordinateCreationTests)
   add_dependencies(check-qt GmatQtChemicalTankApplyTests GmatQtPropSetupApplyTests GmatQtPropSetupCreationTests GmatQtBurnOriginTests)
   add_dependencies(check-qt GmatQtNasaErrorControlTests)
   add_dependencies(check-qt GmatQtNasaForceModelWindowTests)
   add_dependencies(check-qt GmatQtNasaForceModelTransactionsTests)
   add_dependencies(check-qt GmatQtNasaForceModelCloneTests)
   add_dependencies(check-qt GmatQtNasaGravityValidationTests)
   add_dependencies(check-qt GmatQtNasaGravityDialogTests)
   add_dependencies(check-qt GmatQtNasaUserGravityTests)
   add_dependencies(check-qt GmatQtNasaStateTransitionTests)
   add_dependencies(check-qt GmatQtNasaStationCoordinateTests)
   add_dependencies(check-qt GmatQtNasaCalculatedStateTests)
   add_dependencies(check-qt GmatQtNasaDifferentialTests)
   add_dependencies(check-qt GmatQtNasaSpkTests)
   add_dependencies(check-qt GmatQtSpkEpochOracle GmatQtNasaSpkEpochExecutionTests)
   add_dependencies(check-qt GmatQtLeapSecondInputTests)
   add_dependencies(check-qt GmatQtLeapSecondStateTests)
   add_dependencies(check-qt GmatQtNasaInterfaceDeliveryTests)
   add_dependencies(check-qt GmatQtNasaSpkOutputTests)
   add_dependencies(check-qt GmatQtNasaSpkDraftTests)
   add_dependencies(check-qt GmatQtNasaSpkKernelTests)
   add_dependencies(check-qt GmatQtNasaSpkGroupsTests)
   add_dependencies(check-qt GmatQtNasaPropagationModifierTests)
   add_dependencies(check-qt GmatQtNasaBodyKernelTests)
   add_dependencies(check-qt GmatQtNasaBodyOrientationTests)
   add_dependencies(check-qt GmatQtNasaBodySpiceRotationTests GmatQtNasaLunarOrientationTests GmatQtNasaEarthFk5Tests GmatEopDailyKnotTests GmatQtNasaDefaultBodyOrientationTests)
   add_dependencies(check-qt GmatQtNasaOrbitDefinitionTests GmatQtBrouwerFrameDefinitionTests GmatQtBrouwerFrameContractTests GmatQtSolverBackendCommandTests GmatQtBrouwerTransportTests GmatQtBrouwerTransportObservationTests)
   add_dependencies(check-qt GmatQtSolverCkOutputTests)
   add_dependencies(check-qt GmatQtEstimatorCkObservationTests)
   add_dependencies(check-qt GmatQtDimensionlessInputUnitTests)
   add_dependencies(check-qt GmatQtElectricCoefficientUnitTests)
   add_dependencies(check-qt GmatQtSharedSubscriberScalarBindingTests)
   add_dependencies(check-qt GmatQtFunctionCommandMatrixTests)
   add_dependencies(check-qt GmatQtEnclosingSolverCommandTests)
   add_dependencies(check-qt GmatQtInitialGuessPlotTests)
   add_dependencies(check-qt GmatQtNasaBrouwerCriticalRotationTests GmatQtNasaBrouwerOriginTests)
   add_dependencies(check-qt GmatQtNasaAsymptoteEllipticTests)
   add_dependencies(check-qt GmatQtNasaPlanetodeticTests)
   add_dependencies(check-qt GmatQtNasaOrbitConversionTests)
   add_dependencies(check-qt GmatQtNasaOrbitExtendedConversionTests)
   add_dependencies(check-qt GmatQtPolynomialArrayUnitTests)
   add_dependencies(check-qt GmatQtErrorModelUnitTests)
   add_dependencies(check-qt GmatQtGeometryArrayUnitTests)
   add_dependencies(check-qt GmatQtCovarianceUnitDisplayTests)
   add_dependencies(check-qt GmatQtCommandUnitDisplayTests)
   add_dependencies(check-qt GmatQtAncillaryUnitDisplayTests)
   add_dependencies(check-qt GmatQtPickerUnitDisplayTests)
   add_dependencies(check-qt GmatQtDataDisplayUnitTests)
   add_dependencies(check-qt GmatQtDisplayOptionsUnitTests)
   add_dependencies(check-qt GmatQtEpochUnitTransitionTests)
   add_dependencies(check-qt GmatQtFunctionArgumentUnitTests)
   add_dependencies(check-qt GmatQtOrbitCameraUnitTests)
   add_dependencies(check-qt GmatQtNestedPhysicalUnitTests)
   add_dependencies(check-qt GmatQtNasaOrbitHyperbolicConversionTests)
   add_dependencies(check-qt GmatQtNasaEpochDefinitionTests)
   add_dependencies(check-qt GmatQtNasaEpochLifecycleTests)
   add_dependencies(check-qt GmatQtNasaEpochCloneTests)
   add_dependencies(check-qt GmatQtNasaApplyStateTests)
   add_dependencies(check-qt GmatQtNasaRevertedDraftTests)
   add_dependencies(check-qt GmatQtNasaMarkPointTests)
   add_dependencies(check-qt GmatQtNasaPlotTreePositionTests)
   add_dependencies(check-qt GmatQtNasaPlotReferenceDeletionTests)
   add_dependencies(check-qt GmatQtNasaPlotNoResourcesTests)
   add_dependencies(check-qt GmatQtNasaPenScriptPolicyTests)
   add_dependencies(check-qt GmatQtNasaCommandSummaryExtendedTests)
   add_dependencies(check-qt GmatQtNasaPlotCommandSummaryTests)
   add_dependencies(check-qt GmatQtNasaMissionCommandLoadTests)
   add_dependencies(check-qt GmatQtNasaMissionCommandPanelLoadTests)
   add_dependencies(check-qt GmatQtNasaPlotCommandLifecycleTests)
   add_dependencies(check-qt GmatQtNasaMissionCommandNameCanonicalTests)
   add_dependencies(check-qt GmatQtNasaMissionCommandNameTests)
   add_dependencies(check-qt GmatQtNasaPlotCommandNameTests)
   add_dependencies(check-qt GmatQtNasaBurnVnbAliasTests)
   add_dependencies(check-qt GmatQtNasaGroundTrackBodySymbolTests)
   add_dependencies(check-qt GmatQtNasaBallisticSrpTests)
   add_dependencies(check-qt GmatQtNasaCannonballDragTests)
   add_dependencies(check-qt GmatQtNasaHarmonicGravityTests)
   add_dependencies(check-qt GmatQtNasaAttitudeDefinitionTests)
   add_dependencies(check-qt GmatQtNasaAttitudeFixedFrameTests)
   add_dependencies(check-qt GmatQtNasaVisualTransformTests)
   add_dependencies(check-qt GmatQtPovVisualTests)
   add_dependencies(check-qt GmatQtNasaEphemerisDirectionTests)
   add_dependencies(check-qt GmatQtNasaReportLoopTests)
   add_dependencies(check-qt GmatQtNasaYukonParallelTests)
   add_dependencies(check-qt GmatQtNasaCloneAllTests)
   add_dependencies(check-qt GmatQtNasaSubscriberGlobalLoopTests)
   add_dependencies(check-qt GmatQtNasaBurnObjectLoopTests)
   add_dependencies(check-qt GmatQtNasaConditionalObjectLoopTests)
   add_dependencies(check-qt GmatQtNasaSolverManyTests)
   add_dependencies(check-qt GmatQtNasaSolverLeafTests)
   add_dependencies(check-qt GmatQtMarkerRasterTests)
   add_dependencies(check-qt GmatQtNasaSolverNestingRejectionTests)
   add_dependencies(check-qt GmatQtNasaSolverMenuCatalogueTests)
   add_dependencies(check-qt GmatQtNasaSolverContextTests)
   add_dependencies(check-qt GmatQtNasaSolverTreeTests)
   add_dependencies(check-qt GmatQtNasaCommandTreeTests)
   add_dependencies(check-qt GmatQtNasaObjectSelectionTests)
   add_dependencies(check-qt GmatQtNasaBuiltinSsbTests)
   add_dependencies(check-qt GmatQtNasaFrameDeleteTests)
   add_dependencies(check-qt GmatQtNasaBodyOpenTests)
   add_dependencies(check-qt GmatQtNasaInterpolatorOrderTests)
   add_dependencies(check-qt GmatQtNasaReportOutputTests GmatQtNasaEphemerisSamplingTests GmatQtNasaEclipseResultTests GmatQtNasaSolverEphemerisTests GmatQtNasaBatchEphemerisTests GmatQtNasaBatchModeTests GmatQtNasaBatchFormatTests GmatQtNasaBatchSpkTests GmatQtNasaFilterFormatTests)
   add_dependencies(check-qt GmatQtNasaMultiTargetContactTests GmatQtMultiTargetContactParameterTests)
   add_dependencies(check-qt GmatQtNasaEclipseLightTimeTests GmatQtNasaContactResultTests GmatQtNasaContactOccultationTests)
   add_dependencies(check-qt GmatQtNasaOptimizeControlTests GmatQtNasaOrbitStarControlTests GmatQtNasaOrbitGuideTests GmatQtNasaAssignmentTests GmatQtNasaOrbitalParameterTests GmatQtNasaWindowMenuTests GmatQtNasaToolbarTests GmatQtNasaPlotPresentationTests GmatQtNasaMissionTreeMenuTests)
   add_dependencies(check-qt GmatQtNasaBaryMembershipTests)
   add_dependencies(check-qt GmatQtNasaCommandMechanismTests)
   add_dependencies(check-qt GmatQtNasaPanelMechanismTests)
   add_dependencies(check-qt GmatQtNasaImpulsiveFrameTests)
   add_dependencies(check-qt GmatQtNasaThrusterIntegrationTests)
   add_dependencies(check-qt GmatQtNasaThrusterFrameTests)
   add_dependencies(check-qt GmatQtNasaThrusterPolynomialTests)
   add_dependencies(check-qt GmatQtNasaTankParameterTests)
   add_dependencies(check-qt GmatQtNasaReadonlyGeodeticTests)
   add_dependencies(check-qt GmatQtNasaBetaAngleTests)
   add_dependencies(check-qt GmatQtNasaStmParameterTests)
   add_dependencies(check-qt GmatQtStmSelectedFrameTests)
   add_dependencies(check-qt GmatQtNasaFunctionDefinitionTests)
   add_dependencies(check-qt GmatQtNasaBodyCloseTests)
   add_dependencies(check-qt GmatQtNasaBodyAppearanceTests)
   add_dependencies(check-qt GmatQtNasaBodyControlTests)
   add_dependencies(check-qt GmatQtNasaBodyMechanismTests)
   add_dependencies(check-qt GmatQtNasaClosedLoadTests)
   add_dependencies(check-qt GmatQtNasaNumericalCapacityTests)
   add_dependencies(check-qt GmatQtNasaFk5DynamicsTests)
   add_dependencies(check-qt GmatQtNasaForceControlInventoryTests)
   add_dependencies(check-qt GmatQtNasaPublicationEpochTests)
   add_dependencies(check-qt GmatQtNasaSpkCanonicalEpochTests)
   add_dependencies(check-qt GmatQtNasaSharedSampleTests)
   add_dependencies(check-qt GmatQtNasaOriginRelativeStateTests)
   add_dependencies(check-qt GmatQtNasaObjectAccelerationDerivativeTests)
   add_dependencies(check-qt GmatQtIcrfLoaderLifecycleTests)
   add_dependencies(check-qt GmatQtGroundTrackGeodeticTests)
   add_dependencies(check-qt GmatQtDeFileDomainTests)
   add_dependencies(check-qt GmatQtDeFileDeltaBoundaryTests)
   add_dependencies(check-qt GmatQtNasaSpkWriterBoundaryTests)
   add_dependencies(check-qt GmatQtNasaSrpModelChoiceTests)
   add_dependencies(check-qt GmatQtNasaDragModelChoiceTests)
   add_dependencies(check-qt GmatQtNasaHardwareUnitTests)
   add_dependencies(check-qt GmatQtNasaForceRouteTests)
   add_dependencies(check-qt GmatQtNasaWeatherChoiceTests)
   add_dependencies(check-qt GmatQtNasaForceInputBoundaryTests)
   add_dependencies(check-qt GmatQtNasaUserBodyAllCloneTests)
   add_dependencies(check-qt GmatQtNasaUserBodyCloneRenameTests)
   add_dependencies(check-qt GmatQtNasaUserBodyDeleteTests)
   add_dependencies(check-qt GmatQtNasaUserBodyRenameTests)
   add_dependencies(check-qt GmatQtNasaUserBodyDefaultCloneTests)
   add_dependencies(check-qt GmatQtNasaUserBodyCloneTests)
   add_dependencies(check-qt GmatQtNasaClonePolicyTests)
   add_dependencies(check-qt GmatQtNasaCommandReferenceTests)
   add_dependencies(check-qt GmatQtNasaPanelLifecycleTests)
   add_dependencies(check-qt GmatQtNasaControlLeafOrderTests)
   add_dependencies(check-qt GmatQtNasaControlTreeTests)
   add_dependencies(check-qt GmatQtNasaTypedCommitTests)
   add_dependencies(check-qt GmatFunctionOutputScopeTests)
   add_dependencies(check-qt GmatFunctionAutomaticOutputScopeTests)
   add_dependencies(check-qt GmatQtNasaReadonlyTests)
   add_dependencies(check-qt GmatQtNasaFunctionFrameTests)
   add_dependencies(check-qt GmatQtNasaFunctionControlTests)
   add_dependencies(check-qt GmatQtNasaMatlabPathTests)
   add_dependencies(check-qt GmatQtNasaFunctionPathTests)
   add_dependencies(check-qt GmatQtNasaOptimizerRuleTests)
   add_dependencies(check-qt GmatQtNasaMinimizeParameterTests)
   add_dependencies(check-qt GmatQtNasaMinimizeScalarTests)
   add_dependencies(check-qt GmatQtNasaCentralBodyPropagationTests)
   add_dependencies(check-qt GmatQtNasaNamedFrameConsumerTests)
   add_dependencies(check-qt GmatQtNasaInertialDefinitionTests)
   add_dependencies(check-qt GmatQtNasaSaveResourceTests)
   add_dependencies(check-qt GmatQtNasaSaveForceConsumerTests)
   add_dependencies(check-qt GmatQtNasaSaveReadonlyInitializationTests)
   add_dependencies(check-qt GmatSaveSubscriberNativeTests)
   add_dependencies(check-qt GmatQtNasaAttitudeDeclaredFrameTests)
   add_dependencies(check-qt GmatQtNasaFrameStateDefinitionTests)
   add_dependencies(check-qt GmatQtNasaConstraintScalarTests)
   add_dependencies(check-qt GmatQtNasaAchieveParameterTests)
   add_dependencies(check-qt GmatQtAchieveConstantGoalTests)
   add_dependencies(check-qt GmatQtMarsGramControlsTests)
   if(TARGET GmatNativeValueProviderTests)
      add_dependencies(check-qt GmatNativeValueProviderTests)
   endif()
   if(TARGET GmatOemWireOrderTests)
      add_dependencies(check-qt GmatOemWireOrderTests)
   endif()
   if(TARGET GmatOemFileInvariantTests)
      add_dependencies(check-qt GmatOemFileInvariantTests)
   endif()
   if(TARGET GmatStmReadOnlyContractTests)
      add_dependencies(check-qt GmatStmReadOnlyContractTests)
   endif()
   if(TARGET GmatStmFrameReferenceTests)
      add_dependencies(check-qt GmatStmFrameReferenceTests)
   endif()
   if(TARGET GmatStmDomainAtomicityTests)
      add_dependencies(check-qt GmatStmDomainAtomicityTests)
   endif()
   if(TARGET GmatStmFrameMissionTests)
      add_dependencies(check-qt GmatStmFrameMissionTests)
   endif()
   if(TARGET GmatStmBaseAlignmentTests)
      add_dependencies(check-qt GmatStmBaseAlignmentTests)
   endif()
   if(TARGET GmatStmFunctionFrameTests)
      add_dependencies(check-qt GmatStmFunctionFrameTests)
   endif()
   if(TARGET GmatStmSolverFrameTests)
      add_dependencies(check-qt GmatStmSolverFrameTests)
   endif()
   if(TARGET GmatStmFunctionRecoveryTests)
      add_dependencies(check-qt GmatStmFunctionRecoveryTests)
   endif()
   if(TARGET GmatStmOwnerFrameTests)
      add_dependencies(check-qt GmatStmOwnerFrameTests)
   endif()
   if(TARGET GmatStmHarmonicFrameTests)
      add_dependencies(check-qt GmatStmHarmonicFrameTests)
   endif()
   if(TARGET GmatStmHigherZonalFrameTests)
      add_dependencies(check-qt GmatStmHigherZonalFrameTests)
   endif()
   if(TARGET GmatStmTesseralFrameTests)
      add_dependencies(check-qt GmatStmTesseralFrameTests)
   endif()
   if(TARGET GmatStmRelativisticFrameTests)
      add_dependencies(check-qt GmatStmRelativisticFrameTests)
   endif()
   if(TARGET GmatStmSrpFrameTests)
      add_dependencies(check-qt GmatStmSrpFrameTests)
   endif()
   if(TARGET GmatQtUserBodyCloneRecoveryTests)
      add_dependencies(check-qt GmatQtUserBodyCloneRecoveryTests GmatQtDefaultBodyCopyTests GmatQtCloneCatalogCompletionTests)
      add_dependencies(check-qt GmatQtFunctionBracketBoundaryTests)
   endif()
   if(TARGET GmatEphemerisConvergenceTests)
      add_dependencies(check-qt GmatEphemerisConvergenceTests)
   endif()
   if(TARGET GmatCommandContextGapTests)
      add_dependencies(check-qt GmatCommandContextGapTests)
   endif()
   if(TARGET GmatQtMatlabCommandOperationTests)
      add_dependencies(check-qt GmatQtMatlabCommandOperationTests)
   endif()
   if(TARGET GmatQtMissionCreationPositionTests)
      add_dependencies(check-qt GmatQtMissionCreationPositionTests)
   endif()
   if(TARGET GmatQtFormationCloneScopeTests)
      add_dependencies(check-qt GmatQtFormationCloneScopeTests)
   endif()
   if(TARGET GmatStmOwnerFunctionTests)
      add_dependencies(check-qt GmatStmOwnerFunctionTests)
   endif()
   add_dependencies(check-qt GmatQtNasaVaryParameterTests)
   add_dependencies(check-qt GmatQtVaryNumericPickerTests)
   add_dependencies(check-qt GmatQtExactEphemerisPolicyTests)
   add_dependencies(check-qt GmatQtNasaFiniteEndContextTests)
   add_dependencies(check-qt GmatQtNasaFiniteDefaultWorkflowTests)
   add_dependencies(check-qt GmatQtNasaFiniteCommandDefaultTests)
   add_dependencies(check-qt GmatQtNasaFiniteCommandFieldTests)
   add_dependencies(check-qt GmatQtNasaPlotPickerDragTests)
   add_dependencies(check-qt GmatQtNasaPenNoResourcesTests)
   add_dependencies(check-qt GmatQtNasaPenFieldControlTests)
   add_dependencies(check-qt GmatQtNasaPlotFieldControlTests)
   add_dependencies(check-qt GmatQtNasaTypedNameRecoveryTests)
   add_dependencies(check-qt GmatQtNasaTypedResourceNameTests)
   add_dependencies(check-qt GmatQtNasaSolverParentTests)
   add_dependencies(check-qt GmatQtNasaBodyParentCreationTests)
   add_dependencies(check-qt GmatQtNasaToggleCheckboxTests)
   add_dependencies(check-qt GmatQtNasaVisualSliderCatalogueTests)
   add_dependencies(check-qt GmatQtNasaManeuverSelectionTests)
   add_dependencies(check-qt GmatQtNasaIfElseFullGridTests)
   add_dependencies(check-qt GmatQtNasaControlLogicTests)
   add_dependencies(check-qt GmatQtNasaScriptEventCommandTests GmatQtNasaVf13adResourceTests GmatQtNasaIntegratorControlsTests GmatQtNasaFiniteBurnSelectionTests GmatQtNasaResourceScriptTests GmatQtNasaBodyScriptTests GmatQtNasaFormationScriptTests GmatQtNasaFormationTests GmatQtNasaVf13adVaryTests GmatQtNasaVf13adCreationTests GmatQtNasaResourceNameTests GmatQtNasaHelpContactTests GmatQtNasaHelpLinkTests GmatQtNasaScriptPreviewTests GmatQtNasaTrackingFileTests GmatQtNasaUserBodySpkTests GmatQtNasaScientificFileTests GmatQtNasaBodyTextureTests GmatQtNasaEphemerisLocationTests GmatQtNasaFileOutputTests GmatQtNasaXyRegionZoomTests GmatQtNasaCommandSummaryTests GmatQtNasaFunctionEditorControlTests GmatQtNasaSyntaxColorTests GmatQtNasaEditorSearchTests GmatQtNasaPlotCommandResultTests GmatQtNasaControlBoundaryTests GmatQtNasaScriptEventTests GmatQtNasaSaveAttachmentTests GmatQtNasaPropagationStopTests)
   add_dependencies(check-qt GmatQtNasaFunctionValidationIsolationTests)
   add_dependencies(check-qt GmatQtNasaFunctionValidationTests)
   add_dependencies(check-qt GmatQtNasaFunctionDeclarationTests)
   add_dependencies(check-qt GmatQtNasaBurnCanonicalParameterTests)
   add_dependencies(check-qt GmatQtNasaFunctionPropagatorGlobalTests)
   add_dependencies(check-qt GmatQtNasaFunctionResourceTests)
   add_dependencies(check-qt GmatQtNasaExternalPluginTests)
   add_dependencies(check-qt GmatQtNasaFunctionFilePolicyTests)
   add_dependencies(check-qt GmatQtNasaFunctionBuiltinTests)
   add_dependencies(check-qt GmatQtNasaResourceCopyTests)
   add_dependencies(check-qt GmatQtNasaFunctionReferenceTests GmatQtNasaCreatableResourceCatalogTests)
   add_dependencies(check-qt GmatQtNasaFunctionIoTests)
   add_dependencies(check-qt GmatQtNasaSolarAxesTests)
   add_dependencies(check-qt GmatQtNasaTopoRuntimeTests)
   add_dependencies(check-qt GmatQtNasaOriginFrameTests)
   add_dependencies(check-qt GmatQtNasaCircularAxesTests GmatQtNasaObjectPickerTests)
   add_dependencies(check-qt GmatQtNasaObjectAxesTests)
   add_dependencies(check-qt GmatQtNasaDynamicAxesTests)
   add_dependencies(check-qt GmatQtNasaInertialAxesTests)
   add_dependencies(check-qt GmatQtUnicodeFileNameTests)
   add_dependencies(check-qt GmatQtResourceCloneTests GmatQtCloneIncludeTests GmatQtWorksheetOrbitAccessTests GmatQtResourceRenameTests GmatQtAxisRenameTests GmatQtCommandGeometryTests)
   add_dependencies(check-qt GmatQtWorksheetOrbitBodyAccessTests)
   add_dependencies(check-qt GmatQtAnomalyBodyWriteTests GmatQtAchieveScalarFamilyTests GmatQtSaveAttachedPowerConsumerTests)
   add_dependencies(check-qt GmatQtHyperbolicAnomalyWriteTests GmatHyperbolicAnomalyFrameTests GmatQtAttitudeUnitTests)
   if(TARGET build-qt-acceptance)
      add_dependencies(build-qt-acceptance GmatQtHyperbolicAnomalyWriteTests GmatHyperbolicAnomalyFrameTests GmatQtAttitudeUnitTests)
      add_dependencies(build-qt-acceptance GmatQtBrouwerFrameDefinitionTests GmatQtBrouwerFrameContractTests GmatQtBrouwerTransportTests GmatQtBrouwerTransportObservationTests)
      add_dependencies(build-qt-acceptance GmatQtSolverBackendCommandTests)
      add_dependencies(build-qt-acceptance GmatQtSolverCkOutputTests)
      add_dependencies(build-qt-acceptance GmatQtEstimatorCkObservationTests)
      add_dependencies(build-qt-acceptance GmatQtDimensionlessInputUnitTests)
      add_dependencies(build-qt-acceptance GmatQtElectricCoefficientUnitTests)
      add_dependencies(build-qt-acceptance GmatQtPolynomialArrayUnitTests)
      add_dependencies(build-qt-acceptance GmatQtErrorModelUnitTests)
      add_dependencies(build-qt-acceptance GmatQtGeometryArrayUnitTests)
      add_dependencies(build-qt-acceptance GmatQtCovarianceUnitDisplayTests)
      add_dependencies(build-qt-acceptance GmatQtCommandUnitDisplayTests)
      add_dependencies(build-qt-acceptance GmatQtAncillaryUnitDisplayTests)
      add_dependencies(build-qt-acceptance GmatQtPickerUnitDisplayTests)
      add_dependencies(build-qt-acceptance GmatQtDataDisplayUnitTests)
      add_dependencies(build-qt-acceptance GmatQtDisplayOptionsUnitTests)
      add_dependencies(build-qt-acceptance GmatQtEpochUnitTransitionTests)
      add_dependencies(build-qt-acceptance GmatQtFunctionArgumentUnitTests)
      add_dependencies(build-qt-acceptance GmatQtOrbitCameraUnitTests)
      add_dependencies(build-qt-acceptance GmatQtNestedPhysicalUnitTests)
      add_dependencies(build-qt-acceptance GmatQtStmSelectedFrameTests)
      add_dependencies(build-qt-acceptance GmatQtSharedSubscriberScalarBindingTests)
      add_dependencies(build-qt-acceptance GmatQtFunctionCommandMatrixTests)
      add_dependencies(build-qt-acceptance GmatQtEnclosingSolverCommandTests)
      add_dependencies(build-qt-acceptance GmatQtInitialGuessPlotTests)
   endif()
   add_dependencies(check-qt GmatQtSaveLegacyNamedForceTests GmatSaveNamedResourceEligibilityTests)
   if(TARGET GmatSncProcessNoiseStateTests)
      add_dependencies(check-qt GmatSncProcessNoiseStateTests)
   endif()
   add_dependencies(check-qt GmatQtFocusUndoTests GmatQtWorkspaceReachabilityTests GmatQtPreviewLifetimeTests GmatQtObjectVelocityTests GmatQtMissionLabelWriteTests)
   add_dependencies(check-qt GmatQtSpiceDiagnosticTests)

   # One opt-in observer shared by every C++ test. Normal CTest runs leave it
   # dormant. It is deliberately not linked into GmatQt or its frontend library.
   add_library(GmatQtAcceptanceSupport OBJECT tests/AcceptanceSupport.cpp)
   add_dependencies(check-qt GmatQtNasaSummaryA1Tests)
   add_dependencies(check-qt GmatBrouwerRotationCovarianceTests GmatNasaDirectOrbitConversionTests)
   add_dependencies(check-qt GmatQtNasaPlanetodeticConversionTests)
   target_link_libraries(GmatQtAcceptanceSupport PRIVATE Qt6::Widgets)
   get_property(qt_acceptance_targets DIRECTORY PROPERTY BUILDSYSTEM_TARGETS)
   set(qt_acceptance_executables)
   foreach(qt_acceptance_target IN LISTS qt_acceptance_targets)
      if(qt_acceptance_target MATCHES "^GmatQt.*Tests$")
         target_sources(${qt_acceptance_target} PRIVATE $<TARGET_OBJECTS:GmatQtAcceptanceSupport>)
         list(APPEND qt_acceptance_executables ${qt_acceptance_target})
      endif()
   endforeach()
   add_executable(GmatQtAcceptanceProbe tests/AcceptanceObserverProbe.cpp $<TARGET_OBJECTS:GmatQtAcceptanceSupport>)
   target_link_libraries(GmatQtAcceptanceProbe PRIVATE Qt6::Widgets)
   add_dependencies(check-qt GmatQtNasaCommandLifecycleTests)
   add_custom_target(build-qt-acceptance DEPENDS GmatQt GmatQtAcceptanceProbe ${qt_acceptance_executables})
   if(TARGET GmatQtSpkEpochOracle)
      add_dependencies(build-qt-acceptance GmatQtSpkEpochOracle)
   endif()
   add_dependencies(build-qt-acceptance GmatQtAchieveConstantGoalTests)
   add_dependencies(build-qt-acceptance GmatQtMarsGramControlsTests)
   if(TARGET GmatNativeValueProviderTests)
      add_dependencies(build-qt-acceptance GmatNativeValueProviderTests)
   endif()
   if(TARGET GmatOemWireOrderTests)
      add_dependencies(build-qt-acceptance GmatOemWireOrderTests)
   endif()
   if(TARGET GmatOemFileInvariantTests)
      add_dependencies(build-qt-acceptance GmatOemFileInvariantTests)
   endif()
   if(TARGET GmatStmReadOnlyContractTests)
      add_dependencies(build-qt-acceptance GmatStmReadOnlyContractTests)
   endif()
   if(TARGET GmatStmFrameReferenceTests)
      add_dependencies(build-qt-acceptance GmatStmFrameReferenceTests)
   endif()
   if(TARGET GmatStmDomainAtomicityTests)
      add_dependencies(build-qt-acceptance GmatStmDomainAtomicityTests)
   endif()
   if(TARGET GmatStmFrameMissionTests)
      add_dependencies(build-qt-acceptance GmatStmFrameMissionTests)
   endif()
   if(TARGET GmatStmBaseAlignmentTests)
      add_dependencies(build-qt-acceptance GmatStmBaseAlignmentTests)
   endif()
   if(TARGET GmatStmFunctionFrameTests)
      add_dependencies(build-qt-acceptance GmatStmFunctionFrameTests)
   endif()
   if(TARGET GmatStmSolverFrameTests)
      add_dependencies(build-qt-acceptance GmatStmSolverFrameTests)
   endif()
   if(TARGET GmatStmFunctionRecoveryTests)
      add_dependencies(build-qt-acceptance GmatStmFunctionRecoveryTests)
   endif()
   if(TARGET GmatStmOwnerFrameTests)
      add_dependencies(build-qt-acceptance GmatStmOwnerFrameTests)
   endif()
   if(TARGET GmatStmHarmonicFrameTests)
      add_dependencies(build-qt-acceptance GmatStmHarmonicFrameTests)
   endif()
   if(TARGET GmatStmHigherZonalFrameTests)
      add_dependencies(build-qt-acceptance GmatStmHigherZonalFrameTests)
   endif()
   if(TARGET GmatStmTesseralFrameTests)
      add_dependencies(build-qt-acceptance GmatStmTesseralFrameTests)
   endif()
   if(TARGET GmatStmRelativisticFrameTests)
      add_dependencies(build-qt-acceptance GmatStmRelativisticFrameTests)
   endif()
   if(TARGET GmatStmSrpFrameTests)
      add_dependencies(build-qt-acceptance GmatStmSrpFrameTests)
   endif()
   if(TARGET GmatQtUserBodyCloneRecoveryTests)
      add_dependencies(build-qt-acceptance GmatQtUserBodyCloneRecoveryTests GmatQtDefaultBodyCopyTests GmatQtCloneCatalogCompletionTests)
      add_dependencies(build-qt-acceptance GmatQtFunctionBracketBoundaryTests)
   endif()
   if(TARGET GmatEphemerisConvergenceTests)
      add_dependencies(build-qt-acceptance GmatEphemerisConvergenceTests)
   endif()
   if(TARGET GmatCommandContextGapTests)
      add_dependencies(build-qt-acceptance GmatCommandContextGapTests)
   endif()
   if(TARGET GmatQtMatlabCommandOperationTests)
      add_dependencies(build-qt-acceptance GmatQtMatlabCommandOperationTests)
   endif()
   if(TARGET GmatQtMissionCreationPositionTests)
      add_dependencies(build-qt-acceptance GmatQtMissionCreationPositionTests)
   endif()
   if(TARGET GmatQtFormationCloneScopeTests)
      add_dependencies(build-qt-acceptance GmatQtFormationCloneScopeTests)
   endif()
   if(TARGET GmatStmOwnerFunctionTests)
      add_dependencies(build-qt-acceptance GmatStmOwnerFunctionTests)
   endif()
   add_dependencies(build-qt-acceptance GmatSaveSubscriberNativeTests)
   if(UNIX AND NOT APPLE)
      add_dependencies(check-qt GmatOemNumericFieldsTests)
      add_dependencies(build-qt-acceptance GmatOemNumericFieldsTests)
      add_dependencies(check-qt GmatNestedSolverValidationTests)
      add_dependencies(build-qt-acceptance GmatNestedSolverValidationTests)
      add_dependencies(check-qt GmatCustomFovNativePathsTests)
      add_dependencies(build-qt-acceptance GmatCustomFovNativePathsTests)
      add_dependencies(check-qt GmatOptimizerEndTargetTests)
      add_dependencies(build-qt-acceptance GmatOptimizerEndTargetTests)
      add_dependencies(check-qt GmatAchieveConstantGoalTests)
      add_dependencies(build-qt-acceptance GmatAchieveConstantGoalTests)
      add_dependencies(check-qt GmatOrbitParameterEpochTests)
      add_dependencies(build-qt-acceptance GmatOrbitParameterEpochTests)
      add_dependencies(check-qt GmatPlanetBplaneSampleTests)
      add_dependencies(build-qt-acceptance GmatPlanetBplaneSampleTests)
      add_dependencies(check-qt GmatVaryLiteralControlTests)
      add_dependencies(build-qt-acceptance GmatVaryLiteralControlTests)
      add_dependencies(check-qt GmatAchieveOperandRoleTests)
      add_dependencies(build-qt-acceptance GmatAchieveOperandRoleTests)
      add_dependencies(check-qt GmatConstraintOperandRoleTests)
      add_dependencies(build-qt-acceptance GmatConstraintOperandRoleTests)
      foreach(save_legacy_kind Resource Readonly Attachment ForceConsumer)
         add_dependencies(check-qt GmatQtSaveLegacy${save_legacy_kind}Tests)
         add_dependencies(build-qt-acceptance GmatQtSaveLegacy${save_legacy_kind}Tests)
      endforeach()
      add_dependencies(check-qt GmatMatlabServiceResourceTests)
      add_dependencies(build-qt-acceptance GmatMatlabServiceResourceTests)
      add_dependencies(check-qt GmatEphemerisCountPolicyTests)
      add_dependencies(build-qt-acceptance GmatEphemerisCountPolicyTests)
      add_dependencies(check-qt GmatOrbitOriginEpochTests)
      add_dependencies(build-qt-acceptance GmatOrbitOriginEpochTests)
      add_dependencies(check-qt GmatQtNasaSolverControlSummaryTests)
   endif()
   set(qt_acceptance_snapshot)
   set(qt_acceptance_watch_options --visible --max-screenshots 0)
   if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
      set(qt_acceptance_snapshot --snapshot)
      list(APPEND qt_acceptance_watch_options --start-minimized)
   endif()
   add_custom_target(check-qt-acceptance
      COMMAND ${CMAKE_CTEST_COMMAND} --test-dir "${CMAKE_BINARY_DIR}" -C "$<CONFIG>"
         -L "^qt-(acceptance|tutorial)-support$" -LE "^qt-gui$" --output-on-failure
      COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunAcceptance.py"
         --build-dir "${CMAKE_BINARY_DIR}" --config "$<CONFIG>" --max-screenshots 0 ${qt_acceptance_snapshot}
      DEPENDS build-qt-acceptance USES_TERMINAL VERBATIM)
   add_custom_target(watch-qt-acceptance
      COMMAND ${CMAKE_CTEST_COMMAND} --test-dir "${CMAKE_BINARY_DIR}" -C "$<CONFIG>"
         -L "^qt-(acceptance|tutorial)-support$" -LE "^qt-gui$" --output-on-failure
      COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunAcceptance.py"
         --build-dir "${CMAKE_BINARY_DIR}" --config "$<CONFIG>" ${qt_acceptance_watch_options} ${qt_acceptance_snapshot}
      DEPENDS build-qt-acceptance USES_TERMINAL VERBATIM)
   add_test(NAME QtAcceptance.RunnerContract COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/AcceptanceRunnerTests.py" "$<TARGET_FILE:GmatQtAcceptanceProbe>")
   set_tests_properties(QtAcceptance.RunnerContract PROPERTIES LABELS qt-acceptance-support TIMEOUT 30)
   if(UNIX AND NOT APPLE AND QT_XVFB_RUN)
      add_test(NAME QtAcceptance.CheckpointBudgetContract COMMAND "${Python3_EXECUTABLE}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/AcceptanceBudgetTests.py" "$<TARGET_FILE:GmatQtAcceptanceProbe>" "${CMAKE_CURRENT_BINARY_DIR}/checkpoint-budget-evidence")
      set_tests_properties(QtAcceptance.CheckpointBudgetContract PROPERTIES LABELS qt-acceptance-support TIMEOUT 60)
   endif()
   add_test(NAME QtAcceptance.SnapshotContract COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/AcceptanceSnapshotTests.py")
   set_tests_properties(QtAcceptance.SnapshotContract PROPERTIES LABELS qt-acceptance-support TIMEOUT 30)
   add_test(NAME QtAcceptance.ScreenshotRetention COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/ScreenshotRetentionTests.py")
   set_tests_properties(QtAcceptance.ScreenshotRetention PROPERTIES LABELS qt-acceptance-support TIMEOUT 30)
   add_test(NAME QtAcceptance.NasaTraceability COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaCoverageTests.py")
   add_test(NAME QtAcceptance.EvidenceRecovery COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/AcceptanceRecoveryTests.py")
   set_tests_properties(QtAcceptance.EvidenceRecovery PROPERTIES LABELS qt-acceptance-support TIMEOUT 30)
   add_test(NAME QtAcceptance.CatalogueContracts COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/AcceptanceCatalogTests.py")
   set_tests_properties(QtAcceptance.CatalogueContracts PROPERTIES LABELS qt-acceptance-support TIMEOUT 30)
   add_test(NAME QtAcceptance.ComparatorContracts COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/AcceptanceCompareTests.py")
   set_tests_properties(QtAcceptance.ComparatorContracts PROPERTIES LABELS qt-acceptance-support TIMEOUT 30)
   add_test(NAME QtAcceptance.ReportExportContracts COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/AcceptanceReportExportTests.py")
   set_tests_properties(QtAcceptance.ReportExportContracts PROPERTIES LABELS qt-acceptance-support TIMEOUT 60)
   if(UNIX AND NOT APPLE)
      add_test(NAME QtAcceptance.SpecializedComparatorContracts COMMAND "${Python3_EXECUTABLE}"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/AcceptanceSpecializedCompareTests.py"
         --output-root "${CMAKE_BINARY_DIR}/specialized-comparator-contracts")
      set_tests_properties(QtAcceptance.SpecializedComparatorContracts PROPERTIES LABELS qt-acceptance-support TIMEOUT 90)
      if(TARGET GmatConsole)
         add_test(NAME QtAcceptance.ConsolePlotExceptions COMMAND "${Python3_EXECUTABLE}"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunConsolePlotAcceptance.py"
            --output-root "${CMAKE_BINARY_DIR}/console-plot-acceptance")
         set_tests_properties(QtAcceptance.ConsolePlotExceptions PROPERTIES LABELS "qt-acceptance-support;native-console" TIMEOUT 90)
      endif()
   endif()
   add_test(NAME QtGui.SpkHermiteOracleContract COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/SpkHermiteOracleTests.py")
   set_tests_properties(QtGui.SpkHermiteOracleContract PROPERTIES LABELS qt-gui TIMEOUT 60)
   add_test(NAME QtGui.BatchSpkOracleContract COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/BatchSpkOracleTests.py")
   set_tests_properties(QtGui.BatchSpkOracleContract PROPERTIES LABELS qt-gui TIMEOUT 60)
   add_test(NAME QtGui.BatchFormatOracleContract COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/BatchFormatOracleTests.py")
   set_tests_properties(QtGui.BatchFormatOracleContract PROPERTIES LABELS qt-gui TIMEOUT 60)
   add_test(NAME QtAcceptance.SaveResourceEvidenceContract COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/AuditSaveResourceEvidenceTests.py")
   set_tests_properties(QtAcceptance.SaveResourceEvidenceContract PROPERTIES LABELS qt-acceptance-support TIMEOUT 60)
   add_test(NAME QtAcceptance.SaveOrbitCartesianEvidenceContract COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/AuditSaveOrbitEvidenceTests.py")
   set_tests_properties(QtAcceptance.SaveOrbitCartesianEvidenceContract PROPERTIES LABELS qt-acceptance-support TIMEOUT 60)
   add_test(NAME QtAcceptance.CcsdsOemB1OracleContract COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/CcsdsOemB1OracleTests.py")
   set_tests_properties(QtAcceptance.CcsdsOemB1OracleContract PROPERTIES LABELS qt-acceptance-support TIMEOUT 60)
   add_test(NAME QtGui.BatchOneStepOracleContract COMMAND "${Python3_EXECUTABLE}"
      "${CMAKE_CURRENT_SOURCE_DIR}/tests/BatchOneStepOracleTests.py")
   set_tests_properties(QtGui.BatchOneStepOracleContract PROPERTIES LABELS qt-gui TIMEOUT 60)
   set_tests_properties(QtAcceptance.NasaTraceability PROPERTIES LABELS qt-acceptance-support TIMEOUT 30)
   foreach(yukon_parallel_case Single DuplicateLower ReverseLower EqualLower OffsetParallel NonlinearInitialParallel ElasticSlackEndpoints UpperDuplicate UpperReverse MixedLower MixedUpper ScaledLower UpperBoundSteps LowerBoundSteps)
      add_test(NAME QtAcceptance.NasaYukonParallel${yukon_parallel_case} COMMAND GmatQtNasaYukonParallelTests ${yukon_parallel_case})
      set_tests_properties(QtAcceptance.NasaYukonParallel${yukon_parallel_case} PROPERTIES LABELS "qt-gui;qt-acceptance-transaction;qt-acceptance-support" TIMEOUT 30)
   endforeach()
   add_test(NAME QtAcceptance.YukonQP COMMAND GmatQtYukonQPTests)
   set_tests_properties(QtAcceptance.YukonQP PROPERTIES LABELS qt-acceptance-support TIMEOUT 30)
   foreach(elastic_case feasible infeasible-tight infeasible-wide)
      add_test(NAME QtAcceptance.YukonElasticTolerance-${elastic_case}
         COMMAND GmatQtYukonElasticToleranceTests ${elastic_case})
      set_tests_properties(QtAcceptance.YukonElasticTolerance-${elastic_case}
         PROPERTIES LABELS qt-acceptance-support TIMEOUT 30)
   endforeach()
   add_test(NAME QtAcceptance.NotAKnotColdCopy COMMAND GmatQtNotAKnotColdCopyTests)
   foreach(orientation_case Composition InvalidGeometry Dispatch BaseAlignment)
      add_test(NAME QtAcceptance.OrientationOnly${orientation_case}
         COMMAND GmatQtOrientationOnlyTests "${qt_test_startup}" ${orientation_case})
      set_tests_properties(QtAcceptance.OrientationOnly${orientation_case}
         PROPERTIES LABELS qt-acceptance-support TIMEOUT 30)
   endforeach()
   add_dependencies(check-qt GmatQtOrientationOnlyTests)
   add_dependencies(check-qt GmatQtNasaVf13adProgressTests)
   add_dependencies(check-qt GmatQtNasaUnitInputTests)
   foreach(acceleration_context_case Force Lifetime)
      add_test(NAME QtAcceptance.AccelerationContext${acceleration_context_case}
         COMMAND GmatQtAccelerationContextTests "${qt_test_startup}" ${acceleration_context_case})
      set_tests_properties(QtAcceptance.AccelerationContext${acceleration_context_case}
         PROPERTIES LABELS qt-acceptance-support TIMEOUT 60)
   endforeach()
   add_test(NAME QtAcceptance.AccelerationHandoff
      COMMAND GmatQtAccelerationHandoffTests "${qt_test_startup}")
   set_tests_properties(QtAcceptance.AccelerationHandoff PROPERTIES LABELS qt-acceptance-support TIMEOUT 60)
   foreach(report_state_case Forward Central)
      add_test(NAME QtAcceptance.SolverReportState${report_state_case}
         COMMAND GmatQtSolverReportStateTests "${qt_test_startup}" ${report_state_case})
      set_tests_properties(QtAcceptance.SolverReportState${report_state_case}
         PROPERTIES LABELS qt-acceptance-support TIMEOUT 60)
   endforeach()
   set_tests_properties(QtAcceptance.NotAKnotColdCopy PROPERTIES LABELS qt-acceptance-support TIMEOUT 30)
   if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
      add_test(NAME QtAcceptance.NotAKnotColdInitialization COMMAND GmatQtNotAKnotColdInitializationTests)
      set_tests_properties(QtAcceptance.NotAKnotColdInitialization PROPERTIES LABELS qt-acceptance-support TIMEOUT 30)
   endif()
   if(TARGET GmatQtForGuardTests)
      add_test(NAME QtAcceptance.ForGuard COMMAND GmatQtForGuardTests)
      add_test(NAME QtAcceptance.ForRuntimeGuard COMMAND GmatQtForRuntimeGuardTests)
      set_tests_properties(QtAcceptance.ForGuard PROPERTIES LABELS qt-acceptance-support TIMEOUT 30)
      set_tests_properties(QtAcceptance.ForRuntimeGuard PROPERTIES LABELS qt-acceptance-support TIMEOUT 30)
      add_dependencies(check-qt GmatQtForGuardTests)
      add_dependencies(check-qt GmatQtForRuntimeGuardTests)
   endif()
   add_dependencies(check-qt GmatQtNasaBallisticsTests GmatQtNasaResourceLifecycleTests)
   add_dependencies(check-qt GmatQtNasaVaryOptimizePropertyTests)
   add_dependencies(check-qt GmatQtNasaScriptEditorTests)
   add_dependencies(check-qt GmatQtNasaPanelButtonsTests)
endif()

if(TARGET check-qt)
   add_dependencies(check-qt GmatQtNasaPlotAxisSelectionTests GmatQtNasaTrajectoryColorTests GmatQtNasaPlotCadenceTests)
endif()

# Real external C client: opt in with -DPLUGIN_CINTERFACE=ON. No GUI wrapper.
if(PLUGIN_CINTERFACE AND CMAKE_SYSTEM_NAME STREQUAL "Linux")
   add_executable(GmatScalarStopBoundaryTests tests/ScalarStopBoundaryTests.cpp)
   target_include_directories(GmatScalarStopBoundaryTests PRIVATE
      "${PROJECT_SOURCE_DIR}/plugins/CInterfacePlugin/src/plugin"
      "${PROJECT_SOURCE_DIR}/plugins/CInterfacePlugin/src/include")
   # Native public headers retain these warnings; keep other witness warnings fatal.
   target_compile_options(GmatScalarStopBoundaryTests PRIVATE -Wall -Wextra -Werror
      -Wno-error=overloaded-virtual -Wno-error=unused-parameter)
   target_link_libraries(GmatScalarStopBoundaryTests PRIVATE CInterface GmatBase GmatUtil Qt6::Core)
   add_test(NAME QtAcceptance.ScalarStopBoundaries
      COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunScalarStopBoundaries.py"
      --repo "${PROJECT_SOURCE_DIR}" --executable "$<TARGET_FILE:GmatScalarStopBoundaryTests>"
      --startup "$<TARGET_FILE_DIR:GmatQt>/gmat_startup_qt.txt"
      --output-root "${CMAKE_BINARY_DIR}/scalar-stop-acceptance")
   set_tests_properties(QtAcceptance.ScalarStopBoundaries PROPERTIES
      LABELS "qt-acceptance-support;native-scalar-stop" TIMEOUT 420 RESOURCE_LOCK gmat_qt_engine)
   if(TARGET check-qt)
      add_dependencies(check-qt GmatScalarStopBoundaryTests)
   endif()
   if(TARGET build-qt-acceptance)
      add_dependencies(build-qt-acceptance GmatScalarStopBoundaryTests)
   endif()
   add_executable(GmatCapiEphemerisDiscoveryTests tests/CapiEphemerisDiscoveryTests.c)
   set_target_properties(GmatCapiEphemerisDiscoveryTests PROPERTIES C_STANDARD 11 C_STANDARD_REQUIRED YES)
   target_include_directories(GmatCapiEphemerisDiscoveryTests PRIVATE
      "${PROJECT_SOURCE_DIR}/plugins/CInterfacePlugin/src/plugin"
      "${PROJECT_SOURCE_DIR}/plugins/CInterfacePlugin/src/include")
   target_compile_options(GmatCapiEphemerisDiscoveryTests PRIVATE -Wall -Wextra -Werror)
   target_link_libraries(GmatCapiEphemerisDiscoveryTests PRIVATE CInterface m)
   add_test(NAME QtAcceptance.CapiEphemerisDiscovery
      COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunCapiEphemerisDiscovery.py"
      --repo "${PROJECT_SOURCE_DIR}" --executable "$<TARGET_FILE:GmatCapiEphemerisDiscoveryTests>"
      --startup "$<TARGET_FILE_DIR:GmatQt>/gmat_startup_qt.txt"
      --kernel "${CMAKE_CURRENT_SOURCE_DIR}/tests/CapiEphemerisDiscovery.bsp"
      --output-root "${CMAKE_BINARY_DIR}/capi-acceptance")
   set_tests_properties(QtAcceptance.CapiEphemerisDiscovery PROPERTIES
      LABELS "qt-acceptance-support;native-c-api" TIMEOUT 840 RESOURCE_LOCK gmat_qt_engine)
   if(TARGET check-qt)
      add_dependencies(check-qt GmatCapiEphemerisDiscoveryTests)
   endif()
   if(TARGET build-qt-acceptance)
      add_dependencies(build-qt-acceptance GmatCapiEphemerisDiscoveryTests)
   endif()
   add_executable(GmatCapiPropagateAcceptanceTests tests/CapiPropagateAcceptanceTests.c)
   set_target_properties(GmatCapiPropagateAcceptanceTests PROPERTIES C_STANDARD 11 C_STANDARD_REQUIRED YES)
   target_include_directories(GmatCapiPropagateAcceptanceTests PRIVATE
      "${PROJECT_SOURCE_DIR}/plugins/CInterfacePlugin/src/plugin"
      "${PROJECT_SOURCE_DIR}/plugins/CInterfacePlugin/src/include")
   target_compile_options(GmatCapiPropagateAcceptanceTests PRIVATE -Wall -Wextra -Werror)
   target_link_libraries(GmatCapiPropagateAcceptanceTests PRIVATE CInterface m)
   add_test(NAME QtAcceptance.CapiPropagate
      COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunCapiPropagateAcceptance.py"
      --repo "${PROJECT_SOURCE_DIR}" --executable "$<TARGET_FILE:GmatCapiPropagateAcceptanceTests>"
      --startup "$<TARGET_FILE_DIR:GmatQt>/gmat_startup_qt.txt"
      --output-root "${CMAKE_BINARY_DIR}/capi-acceptance")
   set_tests_properties(QtAcceptance.CapiPropagate PROPERTIES
      LABELS "qt-acceptance-support;native-c-api" TIMEOUT 720 RESOURCE_LOCK gmat_qt_engine)
   if(TARGET check-qt)
      add_dependencies(check-qt GmatCapiPropagateAcceptanceTests)
   endif()
   if(TARGET build-qt-acceptance)
      add_dependencies(build-qt-acceptance GmatCapiPropagateAcceptanceTests)
   endif()
   add_executable(GmatNasaCapiSpacecraftConfigurationTests tests/NasaCapiSpacecraftConfigurationTests.c)
   set_target_properties(GmatNasaCapiSpacecraftConfigurationTests PROPERTIES C_STANDARD 11 C_STANDARD_REQUIRED YES)
   target_include_directories(GmatNasaCapiSpacecraftConfigurationTests PRIVATE
      "${PROJECT_SOURCE_DIR}/plugins/CInterfacePlugin/src/plugin"
      "${PROJECT_SOURCE_DIR}/plugins/CInterfacePlugin/src/include")
   target_compile_options(GmatNasaCapiSpacecraftConfigurationTests PRIVATE -Wall -Wextra -Werror)
   target_link_libraries(GmatNasaCapiSpacecraftConfigurationTests PRIVATE CInterface m dl)
   add_test(NAME QtAcceptance.NasaCInterfaceSpacecraftConfiguration
      COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunCapiSpacecraftConfigurationAcceptance.py"
      --repo "${PROJECT_SOURCE_DIR}" --executable "$<TARGET_FILE:GmatNasaCapiSpacecraftConfigurationTests>"
      --output-root "${CMAKE_BINARY_DIR}/capi-acceptance")
   set_tests_properties(QtAcceptance.NasaCInterfaceSpacecraftConfiguration PROPERTIES LABELS "qt-acceptance-support;native-c-api" TIMEOUT 90)
   add_executable(GmatNasaCapiAcceptanceTests tests/NasaCapiAcceptanceTests.c)
   set_target_properties(GmatNasaCapiAcceptanceTests PROPERTIES C_STANDARD 11 C_STANDARD_REQUIRED YES)
   target_include_directories(GmatNasaCapiAcceptanceTests PRIVATE
      "${PROJECT_SOURCE_DIR}/plugins/CInterfacePlugin/src/plugin"
      "${PROJECT_SOURCE_DIR}/plugins/CInterfacePlugin/src/include")
   target_compile_options(GmatNasaCapiAcceptanceTests PRIVATE -Wall -Wextra -Werror)
   target_link_libraries(GmatNasaCapiAcceptanceTests PRIVATE CInterface m dl)
   add_executable(GmatNasaCapiSpacecraftEpochTests tests/NasaCapiSpacecraftEpochTests.c)
   set_target_properties(GmatNasaCapiSpacecraftEpochTests PROPERTIES C_STANDARD 11 C_STANDARD_REQUIRED YES)
   target_include_directories(GmatNasaCapiSpacecraftEpochTests PRIVATE
      "${PROJECT_SOURCE_DIR}/plugins/CInterfacePlugin/src/plugin"
      "${PROJECT_SOURCE_DIR}/plugins/CInterfacePlugin/src/include")
   target_compile_options(GmatNasaCapiSpacecraftEpochTests PRIVATE -Wall -Wextra -Werror)
   target_link_libraries(GmatNasaCapiSpacecraftEpochTests PRIVATE CInterface m dl)
   add_test(NAME QtAcceptance.NasaCInterfaceSpacecraftEpoch
      COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunCapiSpacecraftEpochAcceptance.py"
      --repo "${PROJECT_SOURCE_DIR}" --executable "$<TARGET_FILE:GmatNasaCapiSpacecraftEpochTests>"
      --output-root "${CMAKE_BINARY_DIR}/capi-acceptance")
   set_tests_properties(QtAcceptance.NasaCInterfaceSpacecraftEpoch PROPERTIES LABELS "qt-acceptance-support;native-c-api" TIMEOUT 90)
   add_executable(GmatNasaCapiSummaryTests tests/NasaCapiSummaryTests.c)
   set_target_properties(GmatNasaCapiSummaryTests PROPERTIES C_STANDARD 11 C_STANDARD_REQUIRED YES)
   target_include_directories(GmatNasaCapiSummaryTests PRIVATE
      "${PROJECT_SOURCE_DIR}/plugins/CInterfacePlugin/src/plugin"
      "${PROJECT_SOURCE_DIR}/plugins/CInterfacePlugin/src/include")
   target_compile_options(GmatNasaCapiSummaryTests PRIVATE -Wall -Wextra -Werror)
   target_link_libraries(GmatNasaCapiSummaryTests PRIVATE CInterface m dl)
   add_executable(GmatNasaCapiStoppedSummaryTests tests/NasaCapiStoppedSummaryTests.c)
   set_target_properties(GmatNasaCapiStoppedSummaryTests PROPERTIES C_STANDARD 11 C_STANDARD_REQUIRED YES)
   target_include_directories(GmatNasaCapiStoppedSummaryTests PRIVATE
      "${PROJECT_SOURCE_DIR}/plugins/CInterfacePlugin/src/plugin"
      "${PROJECT_SOURCE_DIR}/plugins/CInterfacePlugin/src/include")
   target_compile_options(GmatNasaCapiStoppedSummaryTests PRIVATE -Wall -Wextra -Werror)
   target_link_libraries(GmatNasaCapiStoppedSummaryTests PRIVATE CInterface m dl)
   add_library(GmatNasaCapiSummaryMetadataProbe MODULE tests/NasaCapiSummaryMetadataProbe.cpp)
   target_link_libraries(GmatNasaCapiSummaryMetadataProbe PRIVATE CInterface GmatBase GmatUtil)
   add_test(NAME QtAcceptance.NasaCInterfaceSummary
      COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunCapiSummaryAcceptance.py"
      --repo "${PROJECT_SOURCE_DIR}" --executable "$<TARGET_FILE:GmatNasaCapiSummaryTests>"
      --metadata-probe "$<TARGET_FILE:GmatNasaCapiSummaryMetadataProbe>"
      --output-root "${CMAKE_BINARY_DIR}/capi-acceptance")
   set_tests_properties(QtAcceptance.NasaCInterfaceSummary PROPERTIES LABELS "qt-acceptance-support;native-c-api" TIMEOUT 90)
   add_test(NAME QtAcceptance.NasaCInterfaceStopped
      COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunCapiSummaryAcceptance.py"
      --repo "${PROJECT_SOURCE_DIR}" --executable "$<TARGET_FILE:GmatNasaCapiStoppedSummaryTests>"
      --metadata-probe "$<TARGET_FILE:GmatNasaCapiSummaryMetadataProbe>" --stopped
      --output-root "${CMAKE_BINARY_DIR}/capi-acceptance")
   set_tests_properties(QtAcceptance.NasaCInterfaceStopped PROPERTIES LABELS "qt-acceptance-support;native-c-api" TIMEOUT 90)
   add_test(NAME QtAcceptance.NasaCInterfaceRuntimeerror
      COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunCapiSummaryAcceptance.py"
      --repo "${PROJECT_SOURCE_DIR}" --executable "$<TARGET_FILE:GmatNasaCapiStoppedSummaryTests>"
      --metadata-probe "$<TARGET_FILE:GmatNasaCapiSummaryMetadataProbe>" --runtime-error
      --output-root "${CMAKE_BINARY_DIR}/capi-acceptance")
   set_tests_properties(QtAcceptance.NasaCInterfaceRuntimeerror PROPERTIES LABELS "qt-acceptance-support;native-c-api" TIMEOUT 90)
   add_library(GmatNasaCapiEpochProbe MODULE tests/NasaCapiEpochProbe.cpp)
   target_link_libraries(GmatNasaCapiEpochProbe PRIVATE CInterface GmatBase GmatUtil)
   foreach(capi_case basic stm epoch)
      add_test(NAME QtAcceptance.NasaCInterface${capi_case}
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunCapiAcceptance.py"
         --repo "${PROJECT_SOURCE_DIR}" --executable "$<TARGET_FILE:GmatNasaCapiAcceptanceTests>"
         --mode "${capi_case}" --epoch-probe "$<TARGET_FILE:GmatNasaCapiEpochProbe>"
         --output-root "${CMAKE_BINARY_DIR}/capi-acceptance")
      set_tests_properties(QtAcceptance.NasaCInterface${capi_case} PROPERTIES LABELS "qt-acceptance-support;native-c-api" TIMEOUT 90)
   endforeach()
   if(TARGET check-qt)
      add_dependencies(check-qt GmatNasaCapiAcceptanceTests GmatNasaCapiEpochProbe GmatNasaCapiSummaryTests GmatNasaCapiStoppedSummaryTests GmatNasaCapiSummaryMetadataProbe)
      add_dependencies(check-qt GmatNasaCapiSpacecraftEpochTests)
      add_dependencies(check-qt GmatNasaCapiSpacecraftConfigurationTests)
   endif()
   if(TARGET build-qt-acceptance)
      add_dependencies(build-qt-acceptance GmatNasaCapiAcceptanceTests GmatNasaCapiEpochProbe
         GmatNasaCapiSummaryTests GmatNasaCapiStoppedSummaryTests GmatNasaCapiSummaryMetadataProbe
         GmatNasaCapiSpacecraftEpochTests GmatNasaCapiSpacecraftConfigurationTests)
   endif()
endif()

# Live solver publication membership; all nine viewer/mode combinations share
# one mission stream, avoiding nine independent replays of the same solution.
if(TARGET GmatQtAcceptanceSupport AND CMAKE_SYSTEM_NAME STREQUAL "Linux")
   add_executable(GmatQtNasaSolverPublicationTests tests/NasaSolverPublicationTests.cpp)
   target_sources(GmatQtNasaSolverPublicationTests PRIVATE $<TARGET_OBJECTS:GmatQtAcceptanceSupport>)
   target_link_libraries(GmatQtNasaSolverPublicationTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaSolverPublicationTests GmatQt)
   foreach(publication_solver DC Yukon Nested Mixed)
      add_test(NAME QtGui.NativeNasaSolverPublication${publication_solver}
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtNasaSolverPublicationTests> "${qt_test_startup}" ${publication_solver})
      set_tests_properties(QtGui.NativeNasaSolverPublication${publication_solver} PROPERTIES LABELS qt-gui TIMEOUT 240)
   endforeach()
   if(TARGET check-qt)
      add_dependencies(check-qt GmatQtNasaSolverPublicationTests)
   endif()
   if(TARGET build-qt-acceptance)
      add_dependencies(build-qt-acceptance GmatQtNasaSolverPublicationTests)
   endif()
endif()

if(TARGET check-qt AND TARGET GmatConsole)
   add_dependencies(check-qt GmatConsole)
endif()

if(TARGET check-qt AND TARGET GmatQtNasaGroundIntegrationSkipTests)
   add_dependencies(check-qt GmatQtNasaGroundIntegrationSkipTests)
endif()
if(TARGET check-qt AND TARGET GmatQtAcceptedStepGranularityTests)
   add_dependencies(check-qt GmatQtAcceptedStepGranularityTests GmatQtAcceptedStepTransactionTests GmatQtStepPublicationTests)
endif()
if(TARGET check-qt AND TARGET GmatQtStationCrossingKernelTests)
   add_dependencies(check-qt GmatQtStationCrossingKernelTests)
   add_dependencies(check-qt GmatQtStationEventParameterTests)
endif()

if(TARGET GmatQtPlotIntegrationStepTests)
   foreach(acceptance_target check-qt build-qt-acceptance)
      if(TARGET ${acceptance_target})
         add_dependencies(${acceptance_target} GmatQtPlotIntegrationStepTests GmatQtNasaVaryWarningTests GmatQtNasaLunarOrientationTests GmatQtNasaEarthFk5Tests GmatEopDailyKnotTests GmatQtNasaDefaultBodyOrientationTests)
      endif()
   endforeach()
endif()

if(TARGET GmatQtNasaMsise86Tests)
   foreach(acceptance_target check-qt build-qt-acceptance)
      if(TARGET ${acceptance_target})
         add_dependencies(${acceptance_target} GmatQtNasaMsise86Tests GmatQtNasaMsise86BoundaryTests)
      endif()
   endforeach()
endif()

if(TARGET GmatQtNasaBrouwerCriticalRotationTests)
   foreach(acceptance_target check-qt build-qt-acceptance)
      if(TARGET ${acceptance_target})
         add_dependencies(${acceptance_target} GmatQtNasaBrouwerCriticalRotationTests GmatBrouwerRotationCovarianceTests)
      endif()
   endforeach()
endif()

if(TARGET GmatQtNasaCommandOperationExtensionTests)
   foreach(acceptance_target check-qt build-qt-acceptance)
      if(TARGET ${acceptance_target})
         add_dependencies(${acceptance_target} GmatQtNasaCommandOperationExtensionTests)
      endif()
   endforeach()
endif()

if(TARGET GmatQtNasaCommandBackendOperationTests)
   foreach(acceptance_target check-qt build-qt-acceptance)
      if(TARGET ${acceptance_target})
         add_dependencies(${acceptance_target} GmatQtNasaCommandBackendOperationTests)
      endif()
   endforeach()
endif()

if(TARGET GmatQtNasaCommandNavigationOperationTests)
   foreach(acceptance_target check-qt build-qt-acceptance)
      if(TARGET ${acceptance_target})
         add_dependencies(${acceptance_target} GmatQtNasaCommandNavigationOperationTests)
      endif()
   endforeach()
endif()

if(TARGET GmatNavigationHistorySelectionTests)
   foreach(acceptance_target check-qt build-qt-acceptance)
      if(TARGET ${acceptance_target})
         add_dependencies(${acceptance_target} GmatNavigationHistorySelectionTests)
      endif()
   endforeach()
endif()

if(TARGET GmatQtNasaCommandOutputOperationTests)
   foreach(acceptance_target check-qt build-qt-acceptance)
      if(TARGET ${acceptance_target})
         add_dependencies(${acceptance_target} GmatQtNasaCommandOutputOperationTests)
      endif()
   endforeach()
endif()

if(TARGET GmatQtNasaCommandControlOperationTests)
   foreach(acceptance_target check-qt build-qt-acceptance)
      if(TARGET ${acceptance_target})
         add_dependencies(${acceptance_target} GmatQtNasaCommandControlOperationTests)
      endif()
   endforeach()
endif()

if(TARGET GmatQtNasaCommandSolverParentOperationTests)
   foreach(acceptance_target check-qt build-qt-acceptance)
      if(TARGET ${acceptance_target})
         add_dependencies(${acceptance_target} GmatQtNasaCommandSolverParentOperationTests)
      endif()
   endforeach()
endif()

if(TARGET GmatQtNasaCommandAliasOperationTests)
   foreach(acceptance_target check-qt build-qt-acceptance)
      if(TARGET ${acceptance_target})
         add_dependencies(${acceptance_target} GmatQtNasaCommandAliasOperationTests)
      endif()
   endforeach()
endif()

if(TARGET GmatQtNasaCommandStructuralOperationTests)
   foreach(acceptance_target check-qt build-qt-acceptance)
      if(TARGET ${acceptance_target})
         add_dependencies(${acceptance_target} GmatQtNasaCommandStructuralOperationTests)
      endif()
   endforeach()
endif()

foreach(disposition_target GmatQtNasaCommandPrepareRestrictionTests GmatQtNasaCommandPrepareProtectedOperationTests GmatQtNasaCommandPrepareOperationTests GmatQtNasaCommandHiddenDispositionTests)
   if(TARGET ${disposition_target})
      foreach(acceptance_target check-qt build-qt-acceptance)
         if(TARGET ${acceptance_target})
            add_dependencies(${acceptance_target} ${disposition_target})
         endif()
      endforeach()
   endif()
endforeach()

if(TARGET GmatQtNasaNestedEphemerisTests)
   foreach(acceptance_target check-qt build-qt-acceptance)
      if(TARGET ${acceptance_target})
         add_dependencies(${acceptance_target} GmatQtNasaNestedEphemerisTests)
      endif()
   endforeach()
endif()

if(TARGET GmatQtNasaInterruptedEphemerisTests)
   foreach(acceptance_target check-qt build-qt-acceptance)
      if(TARGET ${acceptance_target})
         add_dependencies(${acceptance_target} GmatQtNasaInterruptedEphemerisTests)
      endif()
   endforeach()
endif()

if(TARGET GmatQtNasaTerminalEphemerisTests)
   foreach(acceptance_target check-qt build-qt-acceptance)
      if(TARGET ${acceptance_target})
         add_dependencies(${acceptance_target} GmatQtNasaTerminalEphemerisTests)
      endif()
   endforeach()
endif()

if(TARGET GmatQtNasaFilterStkTests)
   foreach(acceptance_target check-qt build-qt-acceptance)
      if(TARGET ${acceptance_target})
         add_dependencies(${acceptance_target} GmatQtNasaFilterStkTests)
      endif()
   endforeach()
endif()

if(TARGET GmatQtNasaBatchOutputEdgeTests)
   foreach(acceptance_target check-qt build-qt-acceptance)
      if(TARGET ${acceptance_target})
         add_dependencies(${acceptance_target} GmatQtNasaBatchOutputEdgeTests)
      endif()
   endforeach()
endif()

if(TARGET GmatQtNasaNestedBatchTests)
   foreach(acceptance_target check-qt build-qt-acceptance)
      if(TARGET ${acceptance_target})
         add_dependencies(${acceptance_target} GmatQtNasaNestedBatchTests)
      endif()
   endforeach()
endif()

if(TARGET GmatQtNasaFunctionNavigationScopeTests)
   foreach(acceptance_target check-qt build-qt-acceptance)
      if(TARGET ${acceptance_target})
         add_dependencies(${acceptance_target} GmatQtNasaFunctionNavigationScopeTests)
      endif()
   endforeach()
endif()

if(TARGET GmatQtNasaFunctionResourceCensusTests)
   foreach(acceptance_target check-qt build-qt-acceptance)
      if(TARGET ${acceptance_target})
         add_dependencies(${acceptance_target} GmatQtNasaFunctionResourceCensusTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionParameterRolesTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionVectorResourceTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionGlobalResourceTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionGlobalArrayTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionResourceMetadataTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionRemainingResourceTests)
         add_dependencies(${acceptance_target} GmatFunctionResourceCopyTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionOwnedNamedTests)
         add_dependencies(${acceptance_target} GmatAttitudeResourceCopyTests)
         add_dependencies(${acceptance_target} GmatMathNodeCloneTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionMathResourceTests)
         add_dependencies(${acceptance_target} GmatMathResourceCopyTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionBuiltinScopeTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionBuiltinAutomaticGlobalTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionAutomaticGmatHelperTests GmatQtNasaFunctionAutomaticReferenceTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionBodyTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionOwnedScopeTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionOwnedTypeTests)
         if(TARGET GmatCode500EpochInterpolationTests)
            add_dependencies(${acceptance_target} GmatCode500EpochInterpolationTests)
         endif()
         add_dependencies(${acceptance_target} GmatTextEphemerisEpochTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionParameterBindingTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionSpacecraftFieldBindingTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionBurnParameterBindingTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionFiniteBurnBindingTests)
         add_dependencies(${acceptance_target} GmatQtNasaFiniteBurnReadOnlyTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionSolverParameterBindingTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionHardwareParameterBindingTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionPowerParameterBindingTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionPlateParameterBindingTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionRotationParameterBindingTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionDerivedThrusterBindingTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionAttitudeParameterBindingTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionCartesianFrameBindingTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionSpecialOrbitBindingTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionEnvironmentBindingTests GmatMatrixLiteralAssignmentTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionConicParameterBindingTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionTimeParameterBindingTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionVectorAssignmentTests)
         add_dependencies(${acceptance_target} GmatQtNasaFunctionThrustAngleParameterBindingTests)
         if(TARGET GmatQtThrustAngleParameterNativeTests)
            add_dependencies(${acceptance_target} GmatQtThrustAngleParameterNativeTests)
         endif()
         add_dependencies(${acceptance_target} GmatGetLastStateBindingTests)
         if(TARGET GmatFirstOrderGaussMarkovCopyTests)
            add_dependencies(${acceptance_target} GmatFirstOrderGaussMarkovCopyTests)
         endif()
      endif()
   endforeach()
endif()

# Plugins are declared after src/qtgui, so select from configuration inputs;
# the MatlabInterface dependency is resolved when generation finishes.
if(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND PLUGIN_MATLABINTERFACE AND Matlab_FOUND AND TARGET Qt6::Test)
   add_executable(GmatQtNasaMatlabLibraryWriterTests tests/NasaMatlabLibraryWriterTests.cpp
      $<TARGET_OBJECTS:GmatQtAcceptanceSupport>)
   target_link_libraries(GmatQtNasaMatlabLibraryWriterTests PRIVATE GmatQtFrontend Qt6::Test MatlabInterface)
   target_include_directories(GmatQtNasaMatlabLibraryWriterTests PRIVATE
      "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/interface"
      "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/include"
      "${PROJECT_SOURCE_DIR}/src/gmatutil/util/datawriter"
      ${Matlab_INCLUDE_DIRS})
   add_dependencies(GmatQtNasaMatlabLibraryWriterTests GmatQt MatlabInterface)
   foreach(matlab_writer_profile Dense Records)
      add_test(NAME QtGui.NasaMatlabLibraryWriter${matlab_writer_profile}
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtNasaMatlabLibraryWriterTests>" "${qt_test_startup}" "$<TARGET_LINKER_FILE:MatlabInterface>" "${matlab_writer_profile}")
      set_tests_properties(QtGui.NasaMatlabLibraryWriter${matlab_writer_profile} PROPERTIES
         LABELS "qt-gui;qt-matlab" TIMEOUT 120 RESOURCE_LOCK gmat_qt_engine
         ENVIRONMENT "GMAT_QT_CAPTURE_CHILD_OUTPUT=1"
         WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   add_executable(GmatQtNasaFminconCallbackStartupTests tests/NasaFminconCallbackStartupTests.cpp
      $<TARGET_OBJECTS:GmatQtAcceptanceSupport>)
   target_link_libraries(GmatQtNasaFminconCallbackStartupTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaFminconCallbackStartupTests GmatQt MatlabInterface)
   add_executable(GmatQtNasaFminconProtocolTests tests/NasaFminconProtocolTests.cpp
      $<TARGET_OBJECTS:GmatQtAcceptanceSupport>)
   target_link_libraries(GmatQtNasaFminconProtocolTests PRIVATE GmatQtFrontend Qt6::Test Qt6::Network)
   add_dependencies(GmatQtNasaFminconProtocolTests GmatQt MatlabInterface)
   add_executable(GmatQtNasaFminconIterationProtocolTests tests/NasaFminconIterationProtocolTests.cpp
      $<TARGET_OBJECTS:GmatQtAcceptanceSupport>)
   target_link_libraries(GmatQtNasaFminconIterationProtocolTests PRIVATE GmatQtFrontend Qt6::Test Qt6::Network)
   add_dependencies(GmatQtNasaFminconIterationProtocolTests GmatQt MatlabInterface)
   add_test(NAME QtGui.NasaFminconIterationProtocol
      COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
         "$<TARGET_FILE:GmatQtNasaFminconIterationProtocolTests>" "${qt_test_startup}" "$<TARGET_LINKER_FILE:MatlabInterface>")
   set_tests_properties(QtGui.NasaFminconIterationProtocol PROPERTIES
      LABELS "qt-gui;qt-matlab" TIMEOUT 120 RESOURCE_LOCK gmat_qt_engine
      ENVIRONMENT "GMAT_QT_CAPTURE_CHILD_OUTPUT=1"
      WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   add_test(NAME QtGui.NasaFminconProtocol
      COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
         "$<TARGET_FILE:GmatQtNasaFminconProtocolTests>" "${qt_test_startup}" "$<TARGET_LINKER_FILE:MatlabInterface>")
   set_tests_properties(QtGui.NasaFminconProtocol PROPERTIES
      LABELS "qt-gui;qt-matlab" TIMEOUT 120 RESOURCE_LOCK gmat_qt_engine
      ENVIRONMENT "GMAT_QT_CAPTURE_CHILD_OUTPUT=1"
      WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   add_test(NAME QtGui.NasaFminconCallbackStartup
      COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
         "$<TARGET_FILE:GmatQtNasaFminconCallbackStartupTests>" "${qt_test_startup}" "$<TARGET_LINKER_FILE:MatlabInterface>")
   set_tests_properties(QtGui.NasaFminconCallbackStartup PROPERTIES
      LABELS "qt-gui;qt-matlab" TIMEOUT 120 RESOURCE_LOCK gmat_qt_engine
      ENVIRONMENT "GMAT_QT_CAPTURE_CHILD_OUTPUT=1"
      WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   if(PLUGIN_FMINCONOPTIMIZER)
      set_property(TEST QtGui.NasaFminconCallbackStartup APPEND PROPERTY ENVIRONMENT
         "GMAT_QT_FMINCON_PLUGIN=$<TARGET_LINKER_FILE:FminconOptimizer>")
      add_dependencies(GmatQtNasaFminconCallbackStartupTests FminconOptimizer)
      add_executable(GmatQtNasaFminconSolveTests tests/NasaFminconSolveTests.cpp
         $<TARGET_OBJECTS:GmatQtAcceptanceSupport>)
      target_link_libraries(GmatQtNasaFminconSolveTests PRIVATE GmatQtFrontend Qt6::Test MatlabInterface)
      target_include_directories(GmatQtNasaFminconSolveTests PRIVATE
         "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/interface"
         "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/include"
         ${Matlab_INCLUDE_DIRS})
      add_dependencies(GmatQtNasaFminconSolveTests GmatQt MatlabInterface FminconOptimizer)
      add_executable(GmatQtFminconEphemerisTests tests/FminconEphemerisTests.cpp
         $<TARGET_OBJECTS:GmatQtAcceptanceSupport>)
      target_link_libraries(GmatQtFminconEphemerisTests PRIVATE GmatQtFrontend Qt6::Test MatlabInterface)
      target_include_directories(GmatQtFminconEphemerisTests PRIVATE
         "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/interface"
         "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/include"
         ${Matlab_INCLUDE_DIRS})
      add_dependencies(GmatQtFminconEphemerisTests GmatQt MatlabInterface FminconOptimizer)
      add_test(NAME QtGui.FminconEphemeris
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtFminconEphemerisTests>" "${qt_test_startup}" "$<TARGET_LINKER_FILE:MatlabInterface>"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/FminconEphemerisCases.json")
      set_tests_properties(QtGui.FminconEphemeris PROPERTIES
         LABELS "qt-gui;qt-matlab" TIMEOUT 240 RESOURCE_LOCK gmat_qt_engine
         ENVIRONMENT "GMAT_QT_CAPTURE_CHILD_OUTPUT=1"
         WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      add_executable(GmatQtNasaFminconResourceTests tests/NasaFminconResourceTests.cpp
         $<TARGET_OBJECTS:GmatQtAcceptanceSupport>)
      target_link_libraries(GmatQtNasaFminconResourceTests PRIVATE GmatQtFrontend Qt6::Test MatlabInterface)
      target_include_directories(GmatQtNasaFminconResourceTests PRIVATE
         "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/interface"
         "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/include"
         ${Matlab_INCLUDE_DIRS})
      add_dependencies(GmatQtNasaFminconResourceTests GmatQt MatlabInterface FminconOptimizer)
      add_test(NAME QtGui.NasaFminconResource
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtNasaFminconResourceTests>" "${qt_test_startup}" "$<TARGET_LINKER_FILE:MatlabInterface>")
      set_tests_properties(QtGui.NasaFminconResource PROPERTIES
         LABELS "qt-gui;qt-matlab" TIMEOUT 240 RESOURCE_LOCK gmat_qt_engine
         ENVIRONMENT "GMAT_QT_CAPTURE_CHILD_OUTPUT=1"
         WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      add_executable(GmatQtNasaFminconVaryTests tests/NasaFminconVaryTests.cpp
         $<TARGET_OBJECTS:GmatQtAcceptanceSupport>)
      target_link_libraries(GmatQtNasaFminconVaryTests PRIVATE GmatQtFrontend Qt6::Test MatlabInterface)
      target_include_directories(GmatQtNasaFminconVaryTests PRIVATE
         "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/interface"
         "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/include"
         ${Matlab_INCLUDE_DIRS})
      add_dependencies(GmatQtNasaFminconVaryTests GmatQt MatlabInterface FminconOptimizer)
      foreach(fmincon_vary_case Initial Lower Upper Additive Multiplicative Combined References SelectFmincon SelectVF13ad)
         add_test(NAME QtGui.NasaFminconVary${fmincon_vary_case}
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
               "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
               "$<TARGET_FILE:GmatQtNasaFminconVaryTests>" "${qt_test_startup}" "$<TARGET_LINKER_FILE:MatlabInterface>" "${fmincon_vary_case}")
         set_tests_properties(QtGui.NasaFminconVary${fmincon_vary_case} PROPERTIES
            LABELS "qt-gui;qt-matlab" TIMEOUT 300 RESOURCE_LOCK gmat_qt_engine
            ENVIRONMENT "GMAT_QT_CAPTURE_CHILD_OUTPUT=1"
            WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
      add_executable(GmatQtNasaFminconIterationTests tests/NasaFminconIterationTests.cpp
         $<TARGET_OBJECTS:GmatQtAcceptanceSupport>)
      target_link_libraries(GmatQtNasaFminconIterationTests PRIVATE GmatQtFrontend Qt6::Test MatlabInterface)
      target_include_directories(GmatQtNasaFminconIterationTests PRIVATE
         "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/interface"
         "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/include"
         ${Matlab_INCLUDE_DIRS})
      add_dependencies(GmatQtNasaFminconIterationTests GmatQt MatlabInterface FminconOptimizer)
      foreach(fmincon_iteration_case ConstrainedOn ConstrainedOff ScalarOn UnconstrainedOn IterationLimit EvaluationLimit)
         add_test(NAME QtGui.NasaFminconIteration${fmincon_iteration_case}
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
               "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
               "$<TARGET_FILE:GmatQtNasaFminconIterationTests>" "${qt_test_startup}" "$<TARGET_LINKER_FILE:MatlabInterface>" "${fmincon_iteration_case}")
         set_tests_properties(QtGui.NasaFminconIteration${fmincon_iteration_case} PROPERTIES
            LABELS "qt-gui;qt-matlab" TIMEOUT 360 RESOURCE_LOCK gmat_qt_engine
            ENVIRONMENT "GMAT_QT_CAPTURE_CHILD_OUTPUT=1"
            WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
      add_executable(GmatQtNasaFminconOptionTests tests/NasaFminconOptionTests.cpp
         $<TARGET_OBJECTS:GmatQtAcceptanceSupport>)
      target_link_libraries(GmatQtNasaFminconOptionTests PRIVATE GmatQtFrontend Qt6::Test MatlabInterface)
      target_include_directories(GmatQtNasaFminconOptionTests PRIVATE
         "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/interface"
         "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/include"
         ${Matlab_INCLUDE_DIRS})
      add_dependencies(GmatQtNasaFminconOptionTests GmatQt MatlabInterface FminconOptimizer)
      foreach(fmincon_option_case TolCon TolFun TolX DiffMaxChange DiffMinChange DiffRangeRecovery)
         add_test(NAME QtGui.NasaFminconOption${fmincon_option_case}
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
               "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
               "$<TARGET_FILE:GmatQtNasaFminconOptionTests>" "${qt_test_startup}" "$<TARGET_LINKER_FILE:MatlabInterface>" "${fmincon_option_case}")
         set_tests_properties(QtGui.NasaFminconOption${fmincon_option_case} PROPERTIES
            LABELS "qt-gui;qt-matlab" TIMEOUT 480 RESOURCE_LOCK gmat_qt_engine
            ENVIRONMENT "GMAT_QT_CAPTURE_CHILD_OUTPUT=1"
            WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
      foreach(fmincon_profile Constrained BoundedScalar StopRecovery)
         add_test(NAME QtGui.NasaFminconSolve${fmincon_profile}
            COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
               "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
               "$<TARGET_FILE:GmatQtNasaFminconSolveTests>" "${qt_test_startup}" "$<TARGET_LINKER_FILE:MatlabInterface>" "${fmincon_profile}")
         set_tests_properties(QtGui.NasaFminconSolve${fmincon_profile} PROPERTIES
            LABELS "qt-gui;qt-matlab" TIMEOUT 240 RESOURCE_LOCK gmat_qt_engine
            ENVIRONMENT "GMAT_QT_CAPTURE_CHILD_OUTPUT=1;GMAT_QT_FMINCON_PLUGIN=$<TARGET_LINKER_FILE:FminconOptimizer>"
            WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      endforeach()
      foreach(fmincon_acceptance_target check-qt build-qt-acceptance)
         if(TARGET ${fmincon_acceptance_target})
            add_dependencies(${fmincon_acceptance_target} GmatQtNasaFminconSolveTests GmatQtNasaFminconResourceTests GmatQtNasaFminconVaryTests GmatQtNasaFminconIterationTests GmatQtNasaFminconOptionTests)
            add_dependencies(${fmincon_acceptance_target} GmatQtFminconEphemerisTests)
         endif()
      endforeach()
   endif()
   add_executable(GmatQtNasaMatlabFunctionCreationTests tests/NasaMatlabFunctionCreationTests.cpp
      $<TARGET_OBJECTS:GmatQtAcceptanceSupport>)
   target_link_libraries(GmatQtNasaMatlabFunctionCreationTests PRIVATE GmatQtFrontend Qt6::Test MatlabInterface)
   target_include_directories(GmatQtNasaMatlabFunctionCreationTests PRIVATE
      "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/interface"
      "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/include"
      ${Matlab_INCLUDE_DIRS})
   add_dependencies(GmatQtNasaMatlabFunctionCreationTests GmatQt MatlabInterface)
   add_executable(GmatQtNasaMatlabFunctionIoTests tests/NasaMatlabFunctionIoTests.cpp
      $<TARGET_OBJECTS:GmatQtAcceptanceSupport>)
   target_link_libraries(GmatQtNasaMatlabFunctionIoTests PRIVATE GmatQtFrontend Qt6::Test MatlabInterface)
   target_include_directories(GmatQtNasaMatlabFunctionIoTests PRIVATE
      "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/interface"
      "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/include"
      ${Matlab_INCLUDE_DIRS})
   add_dependencies(GmatQtNasaMatlabFunctionIoTests GmatQt MatlabInterface)
   set(matlab_call_source "${CMAKE_CURRENT_BINARY_DIR}/matlab-call-witness/FunctionIo.cpp")
   set(matlab_call_receipt "${CMAKE_CURRENT_BINARY_DIR}/matlab-call-witness/FunctionIo.json")
   add_custom_command(OUTPUT "${matlab_call_source}" "${matlab_call_receipt}"
      COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/GenerateMatlabCallWitness.py"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaMatlabFunctionIoTests.cpp"
         "${matlab_call_source}" "${matlab_call_receipt}"
      DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaMatlabFunctionIoTests.cpp"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/GenerateMatlabCallWitness.py" VERBATIM)
   set_source_files_properties("${matlab_call_source}" PROPERTIES HEADER_FILE_ONLY TRUE)
   add_executable(GmatQtMatlabCallTests tests/MatlabCallTests.cpp "${matlab_call_source}"
      $<TARGET_OBJECTS:GmatQtAcceptanceSupport>)
   target_link_libraries(GmatQtMatlabCallTests PRIVATE GmatQtFrontend Qt6::Test MatlabInterface)
   target_include_directories(GmatQtMatlabCallTests PRIVATE
      "${CMAKE_CURRENT_SOURCE_DIR}/tests" "${CMAKE_CURRENT_BINARY_DIR}"
      "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/interface"
      "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/include" ${Matlab_INCLUDE_DIRS})
   add_dependencies(GmatQtMatlabCallTests GmatQt MatlabInterface)
   foreach(matlab_call_case Object StringLiteral LiteralRecovery LiteralClose ObjectInOut WrongAliasPayload)
      add_test(NAME QtGui.MatlabCall${matlab_call_case}
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtMatlabCallTests>" "${qt_test_startup}" "$<TARGET_LINKER_FILE:MatlabInterface>" ${matlab_call_case})
      set_tests_properties(QtGui.MatlabCall${matlab_call_case} PROPERTIES
         LABELS "qt-gui;qt-matlab" TIMEOUT 360 RESOURCE_LOCK gmat_qt_engine
         ENVIRONMENT "GMAT_QT_CAPTURE_CHILD_OUTPUT=1" WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(acceptance_target check-qt build-qt-acceptance)
      if(TARGET ${acceptance_target})
         add_dependencies(${acceptance_target} GmatQtMatlabCallTests)
      endif()
   endforeach()
   add_executable(GmatQtNasaMatlabAssignmentDestinationTests tests/NasaMatlabAssignmentDestinationTests.cpp
      $<TARGET_OBJECTS:GmatQtAcceptanceSupport>)
   target_link_libraries(GmatQtNasaMatlabAssignmentDestinationTests PRIVATE GmatQtFrontend Qt6::Test MatlabInterface)
   target_include_directories(GmatQtNasaMatlabAssignmentDestinationTests PRIVATE
      "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/interface"
      "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/include"
      ${Matlab_INCLUDE_DIRS})
   add_dependencies(GmatQtNasaMatlabAssignmentDestinationTests GmatQt MatlabInterface)
   add_executable(GmatQtNasaMatlabInterfaceTreeTests tests/NasaMatlabInterfaceTreeTests.cpp
      $<TARGET_OBJECTS:GmatQtAcceptanceSupport>)
   target_link_libraries(GmatQtNasaMatlabInterfaceTreeTests PRIVATE GmatQtFrontend Qt6::Test MatlabInterface)
   target_include_directories(GmatQtNasaMatlabInterfaceTreeTests PRIVATE
      "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/interface"
      "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/include" ${Matlab_INCLUDE_DIRS})
   add_dependencies(GmatQtNasaMatlabInterfaceTreeTests GmatQt MatlabInterface)
   set(matlab_service_tree_source "${CMAKE_CURRENT_BINARY_DIR}/matlab-service-witness/InterfaceTree.cpp")
   set(matlab_service_tree_receipt "${CMAKE_CURRENT_BINARY_DIR}/matlab-service-witness/InterfaceTree.json")
   add_custom_command(OUTPUT "${matlab_service_tree_source}" "${matlab_service_tree_receipt}"
      COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/GenerateMatlabServiceTreeWitness.py"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaMatlabInterfaceTreeTests.cpp"
         "${matlab_service_tree_source}" "${matlab_service_tree_receipt}"
      DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaMatlabInterfaceTreeTests.cpp"
         "${CMAKE_CURRENT_SOURCE_DIR}/tests/GenerateMatlabServiceTreeWitness.py"
      VERBATIM)
   set_source_files_properties("${matlab_service_tree_source}" PROPERTIES HEADER_FILE_ONLY TRUE)
   add_executable(GmatQtMatlabServiceTreeTests tests/MatlabServiceTreeTests.cpp
      "${matlab_service_tree_source}" $<TARGET_OBJECTS:GmatQtAcceptanceSupport>)
   target_link_libraries(GmatQtMatlabServiceTreeTests PRIVATE GmatQtFrontend Qt6::Test MatlabInterface)
   target_include_directories(GmatQtMatlabServiceTreeTests PRIVATE
      "${CMAKE_CURRENT_SOURCE_DIR}/tests" "${CMAKE_CURRENT_BINARY_DIR}"
      "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/interface"
      "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/include" ${Matlab_INCLUDE_DIRS})
   add_dependencies(GmatQtMatlabServiceTreeTests GmatQt MatlabInterface)
   add_test(NAME QtGui.MatlabServiceTreeAvailable
      COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
         "$<TARGET_FILE:GmatQtMatlabServiceTreeTests>" "${qt_test_startup}" "$<TARGET_LINKER_FILE:MatlabInterface>" Available)
   set_tests_properties(QtGui.MatlabServiceTreeAvailable PROPERTIES
      LABELS "qt-gui;qt-matlab" TIMEOUT 360 RESOURCE_LOCK gmat_qt_engine
      ENVIRONMENT "GMAT_QT_CAPTURE_CHILD_OUTPUT=1" WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   foreach(acceptance_target check-qt build-qt-acceptance)
      if(TARGET ${acceptance_target})
         add_dependencies(${acceptance_target} GmatQtMatlabServiceTreeTests)
      endif()
   endforeach()
   foreach(matlab_interface_case Available Unavailable)
      add_test(NAME QtGui.NasaMatlabInterfaceTree${matlab_interface_case}
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtNasaMatlabInterfaceTreeTests>" "${qt_test_startup}" "$<TARGET_LINKER_FILE:MatlabInterface>" "${matlab_interface_case}")
      set_tests_properties(QtGui.NasaMatlabInterfaceTree${matlab_interface_case} PROPERTIES
         LABELS "qt-gui;qt-matlab" TIMEOUT 360 RESOURCE_LOCK gmat_qt_engine
         ENVIRONMENT "GMAT_QT_CAPTURE_CHILD_OUTPUT=1" WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   if(PLUGIN_CINTERFACE)
      set(GMAT_QT_MATLAB_CINTERFACE_WRAPPER_DIR "${PROJECT_BINARY_DIR}/matlab-c-interface/current" CACHE PATH
         "Isolated generated MATLAB C-interface wrapper directory; choose a fresh directory after input changes")
      set(qt_matlab_cinterface_wrapper_dir "${GMAT_QT_MATLAB_CINTERFACE_WRAPPER_DIR}")
      add_custom_target(GmatMatlabCInterfaceWrapper
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/PrepareMatlabCInterface.py"
            --matlab "${Matlab_MAIN_PROGRAM}" --library "$<TARGET_LINKER_FILE:CInterface>"
            --output "${qt_matlab_cinterface_wrapper_dir}"
         DEPENDS CInterface VERBATIM)
      add_executable(GmatQtNasaMatlabCInterfaceTests tests/NasaMatlabCInterfaceTests.cpp
         $<TARGET_OBJECTS:GmatQtAcceptanceSupport>)
      target_link_libraries(GmatQtNasaMatlabCInterfaceTests PRIVATE GmatQtFrontend Qt6::Test MatlabInterface)
      target_include_directories(GmatQtNasaMatlabCInterfaceTests PRIVATE
         "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/interface"
         "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/include" ${Matlab_INCLUDE_DIRS})
      add_dependencies(GmatQtNasaMatlabCInterfaceTests GmatQt MatlabInterface GmatMatlabCInterfaceWrapper)
      add_test(NAME QtGui.NasaMatlabCInterface
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtNasaMatlabCInterfaceTests>" "${qt_test_startup}" "$<TARGET_LINKER_FILE:MatlabInterface>"
            "$<TARGET_LINKER_FILE:CInterface>" "${PROJECT_SOURCE_DIR}/plugins/CInterfacePlugin/matlab" "${qt_matlab_cinterface_wrapper_dir}")
      set_tests_properties(QtGui.NasaMatlabCInterface PROPERTIES
         LABELS "qt-gui;qt-matlab;native-c-api" TIMEOUT 360 RESOURCE_LOCK gmat_qt_engine
         ENVIRONMENT "GMAT_QT_CAPTURE_CHILD_OUTPUT=1" WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
      foreach(acceptance_target check-qt build-qt-acceptance GmatQtGuiAcceptance GmatQtScriptAcceptance)
         if(TARGET ${acceptance_target})
            add_dependencies(${acceptance_target} GmatQtNasaMatlabCInterfaceTests)
         endif()
      endforeach()
   endif()
   add_executable(GmatQtNasaMatlabMissionCallTests tests/NasaMatlabMissionCallTests.cpp
      $<TARGET_OBJECTS:GmatQtAcceptanceSupport>)
   target_link_libraries(GmatQtNasaMatlabMissionCallTests PRIVATE GmatQtFrontend Qt6::Test MatlabInterface)
   target_include_directories(GmatQtNasaMatlabMissionCallTests PRIVATE
      "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/interface"
      "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/include"
      ${Matlab_INCLUDE_DIRS})
   add_dependencies(GmatQtNasaMatlabMissionCallTests GmatQt MatlabInterface)
   add_executable(GmatQtNasaMatlabScriptEventCallTests tests/NasaMatlabScriptEventCallTests.cpp
      $<TARGET_OBJECTS:GmatQtAcceptanceSupport>)
   target_link_libraries(GmatQtNasaMatlabScriptEventCallTests PRIVATE GmatQtFrontend Qt6::Test MatlabInterface)
   target_include_directories(GmatQtNasaMatlabScriptEventCallTests PRIVATE
      "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/interface"
      "${PROJECT_SOURCE_DIR}/plugins/MatlabInterfacePlugin/src/base/include"
      ${Matlab_INCLUDE_DIRS})
   add_dependencies(GmatQtNasaMatlabScriptEventCallTests GmatQt MatlabInterface)
   foreach(matlab_event_context ScriptEvent NestedScriptEvent)
      add_test(NAME QtGui.NasaMatlabMissionCall${matlab_event_context}
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtNasaMatlabScriptEventCallTests>" "${qt_test_startup}" "$<TARGET_LINKER_FILE:MatlabInterface>" "${matlab_event_context}")
      set_tests_properties(QtGui.NasaMatlabMissionCall${matlab_event_context} PROPERTIES
         LABELS "qt-gui;qt-matlab" TIMEOUT 240 RESOURCE_LOCK gmat_qt_engine
         ENVIRONMENT "GMAT_QT_CAPTURE_CHILD_OUTPUT=1"
         WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(matlab_mission_context Beginning Middle End After AfterBranch If Else For While Target Optimize Nested)
      add_test(NAME QtGui.NasaMatlabMissionCall${matlab_mission_context}
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtNasaMatlabMissionCallTests>" "${qt_test_startup}" "$<TARGET_LINKER_FILE:MatlabInterface>" "${matlab_mission_context}")
      set_tests_properties(QtGui.NasaMatlabMissionCall${matlab_mission_context} PROPERTIES
         LABELS "qt-gui;qt-matlab" TIMEOUT 240 RESOURCE_LOCK gmat_qt_engine
         ENVIRONMENT "GMAT_QT_CAPTURE_CHILD_OUTPUT=1"
         WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(matlab_catalogue_context Target OptimizeAddObjective OptimizeCapacity)
      add_test(NAME QtGui.NasaMatlabMissionCatalogue${matlab_catalogue_context}
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunMatlabMissionCatalogueTest.py"
            "${qt_test_startup}" "$<TARGET_LINKER_FILE:MatlabInterface>"
            "$<TARGET_FILE:GmatQtNasaSolverMenuCatalogueTests>" "${matlab_catalogue_context}")
      set_tests_properties(QtGui.NasaMatlabMissionCatalogue${matlab_catalogue_context} PROPERTIES
         LABELS "qt-gui;qt-matlab" TIMEOUT 240 RESOURCE_LOCK gmat_qt_engine
         ENVIRONMENT "GMAT_QT_CAPTURE_CHILD_OUTPUT=1"
         WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(matlab_io_case Scalar ScalarGlobal Array String QuotedString NumericProperty StringProperty Object NoInput NoOutput Literals InOut LiteralRecovery LiteralClose UndeclaredOutput WrongAliasType)
      add_test(NAME QtGui.NasaMatlabFunctionIo${matlab_io_case}
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtNasaMatlabFunctionIoTests>" "${qt_test_startup}" "$<TARGET_LINKER_FILE:MatlabInterface>" "${matlab_io_case}")
      set_tests_properties(QtGui.NasaMatlabFunctionIo${matlab_io_case} PROPERTIES
         LABELS "qt-gui;qt-matlab" TIMEOUT 240 RESOURCE_LOCK gmat_qt_engine
         ENVIRONMENT "GMAT_QT_CAPTURE_CHILD_OUTPUT=1"
         WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(matlab_destination_case RealParameter StringParameter ArrayElement CartesianParameter Quaternion ThrustAngle1N1 ThrustAngle1N3 ThrustAngle1N4 ThrustAngle2N1 ThrustAngle2N3 ThrustAngle2N4 QuaternionShort QuaternionMatrix QuaternionString QuaternionComplex QuaternionSparse QuaternionND ArrayWholeSmall ArrayWholeLarge AssignmentEntryRealParameter DynamicArrayOutput DynamicArrayInput DynamicArrayInOut DynamicArrayAlias NestedArrayIndices ParameterArrayIndices LiteralArrayInput OutputIndexZero OutputIndexFraction OutputIndexBounds InputIndexBounds InputIndexZero InputIndexFraction AssignmentEntryStringParameter AssignmentEntryQuaternion AssignmentEntryNestedArrayIndices)
      add_test(NAME QtGui.NasaMatlabAssignmentDestination${matlab_destination_case}
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
            "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
            "$<TARGET_FILE:GmatQtNasaMatlabAssignmentDestinationTests>" "${qt_test_startup}" "$<TARGET_LINKER_FILE:MatlabInterface>"
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaMatlabAssignmentDestinationCases.json" ${matlab_destination_case})
      set_tests_properties(QtGui.NasaMatlabAssignmentDestination${matlab_destination_case} PROPERTIES
         LABELS "qt-gui;qt-matlab" TIMEOUT 240 RESOURCE_LOCK gmat_qt_engine
         ENVIRONMENT "GMAT_QT_CAPTURE_CHILD_OUTPUT=1"
         WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   endforeach()
   foreach(matlab_destination_target check-qt build-qt-acceptance)
      if(TARGET ${matlab_destination_target})
         add_dependencies(${matlab_destination_target} GmatQtNasaMatlabAssignmentDestinationTests)
      endif()
   endforeach()
   foreach(named_assignment_family CallGmatFunction CallBuiltinGmatFunction)
      add_qt_test(QtGui.NasaAssignmentNamed${named_assignment_family} GmatQtNasaScriptEventCommandTests
         "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/NasaAssignmentNamed${named_assignment_family}Case.json" ${named_assignment_family})
   endforeach()
   add_executable(GmatFunctionCallLabelTests tests/FunctionCallLabelTests.cpp)
   target_link_libraries(GmatFunctionCallLabelTests PRIVATE GmatBase GmatUtil)
   add_test(NAME QtAcceptance.FunctionCallLabels COMMAND GmatFunctionCallLabelTests)
   set_tests_properties(QtAcceptance.FunctionCallLabels PROPERTIES LABELS "qt-support" TIMEOUT 30)
   foreach(label_support_target check-qt build-qt-acceptance)
      if(TARGET ${label_support_target})
         add_dependencies(${label_support_target} GmatFunctionCallLabelTests)
      endif()
   endforeach()
   add_test(NAME QtGui.NasaMatlabFunctionCreation
      COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env "QT_QPA_PLATFORM=xcb" "LIBGL_ALWAYS_SOFTWARE=1"
         "$<TARGET_FILE:GmatQtNasaMatlabFunctionCreationTests>" "${qt_test_startup}" "$<TARGET_LINKER_FILE:MatlabInterface>")
   set_tests_properties(QtGui.NasaMatlabFunctionCreation PROPERTIES
      LABELS "qt-gui;qt-matlab" TIMEOUT 240 RESOURCE_LOCK gmat_qt_engine
      ENVIRONMENT "GMAT_QT_CAPTURE_CHILD_OUTPUT=1"
      WORKING_DIRECTORY "$<TARGET_FILE_DIR:GmatQt>")
   foreach(acceptance_target check-qt build-qt-acceptance)
      if(TARGET ${acceptance_target})
         add_dependencies(${acceptance_target} GmatQtNasaMatlabFunctionCreationTests)
         add_dependencies(${acceptance_target} GmatQtNasaMatlabFunctionIoTests GmatQtNasaMatlabInterfaceTreeTests)
         add_dependencies(${acceptance_target} GmatQtNasaMatlabMissionCallTests)
         add_dependencies(${acceptance_target} GmatQtNasaMatlabScriptEventCallTests)
         add_dependencies(${acceptance_target} GmatQtNasaFminconCallbackStartupTests)
         add_dependencies(${acceptance_target} GmatQtNasaFminconProtocolTests GmatQtNasaFminconIterationProtocolTests)
         add_dependencies(${acceptance_target} GmatQtNasaMatlabLibraryWriterTests)
      endif()
   endforeach()
endif()

# Independent body-to-reference offset witnesses; original aligned-frame cases remain intact.
if(GMAT_QT_BUILD_TESTS)
   add_executable(GmatQtNasaAttitudeFixedOffsetTests tests/NasaAttitudeFixedOffsetTests.cpp)
   target_link_libraries(GmatQtNasaAttitudeFixedOffsetTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaAttitudeFixedOffsetTests GmatQt)
   foreach(offset_case Inertial Ecliptic Translated BodySpin BodySweep OrbitRadial OrbitVelocity)
      add_test(NAME QtGui.NasaAttitudeFixedOffset${offset_case} COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtNasaAttitudeFixedOffsetTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/AttitudeFixedOffsetCases.json" ${offset_case})
      set_tests_properties(QtGui.NasaAttitudeFixedOffset${offset_case} PROPERTIES LABELS qt-gui TIMEOUT 300)
   endforeach()
endif()

if(GMAT_QT_BUILD_TESTS)
   add_executable(GmatQtNasaAttitudeOffsetScopeTests tests/NasaAttitudeOffsetScopeTests.cpp)
   target_link_libraries(GmatQtNasaAttitudeOffsetScopeTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaAttitudeOffsetScopeTests GmatQt)
   file(READ "${CMAKE_CURRENT_SOURCE_DIR}/tests/AttitudeOffsetScopeCases.json" offset_scope_json)
   string(JSON offset_scope_count LENGTH "${offset_scope_json}" cases)
   math(EXPR offset_scope_last "${offset_scope_count} - 1")
   foreach(offset_scope_index RANGE 0 ${offset_scope_last})
      string(JSON offset_scope_key GET "${offset_scope_json}" cases ${offset_scope_index} key)
      add_test(NAME QtGui.NasaAttitudeOffsetScope${offset_scope_key}
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtNasaAttitudeOffsetScopeTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/AttitudeOffsetScopeCases.json" ${offset_scope_key})
      set_tests_properties(QtGui.NasaAttitudeOffsetScope${offset_scope_key} PROPERTIES LABELS qt-gui TIMEOUT 300 RESOURCE_LOCK gmat_qt_engine)
   endforeach()
endif()

if(GMAT_QT_BUILD_TESTS)
   add_executable(GmatQtNasaAttitudeOffsetBoundaryTests tests/NasaAttitudeOffsetBoundaryTests.cpp)
   target_link_libraries(GmatQtNasaAttitudeOffsetBoundaryTests PRIVATE GmatQtFrontend Qt6::Test)
   add_dependencies(GmatQtNasaAttitudeOffsetBoundaryTests GmatQt)
   file(READ "${CMAKE_CURRENT_SOURCE_DIR}/tests/AttitudeOffsetBoundaryCases.json" offset_boundary_json)
   string(JSON offset_boundary_count LENGTH "${offset_boundary_json}" cases)
   math(EXPR offset_boundary_last "${offset_boundary_count} - 1")
   foreach(offset_boundary_index RANGE 0 ${offset_boundary_last})
      string(JSON offset_boundary_key GET "${offset_boundary_json}" cases ${offset_boundary_index} key)
      add_test(NAME QtGui.NasaAttitudeOffsetBoundary${offset_boundary_key}
         COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         "${CMAKE_COMMAND}" -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtNasaAttitudeOffsetBoundaryTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/AttitudeOffsetBoundaryCases.json" ${offset_boundary_key})
      set_tests_properties(QtGui.NasaAttitudeOffsetBoundary${offset_boundary_key} PROPERTIES LABELS qt-gui TIMEOUT 300 RESOURCE_LOCK gmat_qt_engine)
   endforeach()
endif()

if(GMAT_QT_BUILD_TESTS)
   # These registrations follow the earlier acceptance-target census. Attach
   # its observer and build dependencies explicitly for ordinary CTest reuse.
   foreach(offset_target GmatQtNasaAttitudeFixedOffsetTests GmatQtNasaAttitudeOffsetScopeTests GmatQtNasaAttitudeOffsetBoundaryTests)
      if(TARGET GmatQtAcceptanceSupport)
         target_sources(${offset_target} PRIVATE $<TARGET_OBJECTS:GmatQtAcceptanceSupport>)
      endif()
      if(TARGET check-qt)
         add_dependencies(check-qt ${offset_target})
      endif()
      if(TARGET build-qt-acceptance)
         add_dependencies(build-qt-acceptance ${offset_target})
      endif()
   endforeach()
   add_executable(GmatQtNasaAttitudeFixedOffsetSupportTests tests/NasaAttitudeFixedOffsetSupportTests.cpp)
   target_link_libraries(GmatQtNasaAttitudeFixedOffsetSupportTests PRIVATE GmatQtFrontend)
   # A short test-only hold lets the external observer bind the actual native
   # process maps before this small backend contract exits; no GUI claim.
   add_test(NAME QtGui.NasaAttitudeFixedOffsetSupport COMMAND ${CMAKE_COMMAND} -E env GMAT_QT_TEST_PROCESS_HOLD_MS=250 $<TARGET_FILE:GmatQtNasaAttitudeFixedOffsetSupportTests>)
   set_tests_properties(QtGui.NasaAttitudeFixedOffsetSupport PROPERTIES LABELS "qt-gui;qt-acceptance-support;qt-acceptance-transaction" TIMEOUT 30)
   if(TARGET check-qt)
      add_dependencies(check-qt GmatQtNasaAttitudeFixedOffsetSupportTests)
   endif()
   if(TARGET build-qt-acceptance)
      add_dependencies(build-qt-acceptance GmatQtNasaAttitudeFixedOffsetSupportTests)
   endif()
endif()

if(GMAT_QT_BUILD_TESTS)
   add_executable(GmatQtMcpBridgeTests McpBridgeTests.cpp)
   target_link_libraries(GmatQtMcpBridgeTests PRIVATE GmatQtFrontend)
endif()

if(GMAT_QT_BUILD_TESTS)
   add_dependencies(GmatQtMcpBridgeTests GmatQt)
   foreach(acceptance_target check-qt build-qt-acceptance)
      if(TARGET ${acceptance_target})
         add_dependencies(${acceptance_target} GmatQtMcpBridgeTests)
      endif()
   endforeach()
   if(WIN32 AND Python3_Interpreter_FOUND)
      add_qt_test(QtGui.McpBridge GmatQtMcpBridgeTests "$<TARGET_FILE_DIR:GmatQt>/gmat_startup_qt.txt" "${CMAKE_CURRENT_SOURCE_DIR}/McpBridgeFixture.script")
   elseif(Python3_Interpreter_FOUND AND QT_XVFB_RUN)
      add_test(NAME QtGui.McpBridge COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/tests/RunNativeTest.py" "${QT_XVFB_RUN}"
         ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=xcb LIBGL_ALWAYS_SOFTWARE=1
         $<TARGET_FILE:GmatQtMcpBridgeTests> "${qt_test_startup}" "${CMAKE_CURRENT_SOURCE_DIR}/McpBridgeFixture.script")
   else()
      add_test(NAME QtGui.McpBridge COMMAND ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=offscreen
         $<TARGET_FILE:GmatQtMcpBridgeTests> "$<TARGET_FILE_DIR:GmatQt>/gmat_startup_qt.txt" "${CMAKE_CURRENT_SOURCE_DIR}/McpBridgeFixture.script")
   endif()
   set_tests_properties(QtGui.McpBridge PROPERTIES LABELS qt-gui TIMEOUT 60)
endif()


if(GMAT_QT_BUILD_TESTS AND WIN32)
   set_property(TEST QtGui.McpBridge PROPERTY ENVIRONMENT "QT_PLUGIN_PATH=$<TARGET_FILE_DIR:GmatQt>")
endif()
