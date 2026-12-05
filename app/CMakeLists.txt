set(RLyehPnakotic_APP_ICON "${PROJECT_SOURCE_DIR}/assets/img/cryptex.icns")
set(RLyehPnakotic_APP_ARTWORK "${PROJECT_SOURCE_DIR}/assets/img/vaulketh-cryptex.png")
set(RLyehPnakotic_APP_FONT "${PROJECT_SOURCE_DIR}/assets/font/Metamorphous-Regular.ttf")
set(RLyehPnakotic_ASSET_LICENSE "${PROJECT_SOURCE_DIR}/assets/LICENSE")
set(RLyehPnakotic_FONT_LICENSE "${PROJECT_SOURCE_DIR}/assets/font/LICENSE/OFL.txt")

set_source_files_properties("${RLyehPnakotic_APP_ICON}" PROPERTIES
  MACOSX_PACKAGE_LOCATION Resources
)
set_source_files_properties("${RLyehPnakotic_APP_ARTWORK}" PROPERTIES
  QT_RESOURCE_ALIAS images/vaulketh-cryptex.png
)
set_source_files_properties("${RLyehPnakotic_APP_FONT}" PROPERTIES
  QT_RESOURCE_ALIAS fonts/Metamorphous-Regular.ttf
)
set_source_files_properties("${RLyehPnakotic_ASSET_LICENSE}" PROPERTIES
  QT_RESOURCE_ALIAS licenses/ASSETS.txt
)
set_source_files_properties("${RLyehPnakotic_FONT_LICENSE}" PROPERTIES
  QT_RESOURCE_ALIAS licenses/Metamorphous-OFL.txt
)
qt_add_executable(RLyehPnakoticApp
  main.cpp
  PnakoticController.cpp
  PnakoticController.h
  "${RLyehPnakotic_APP_ICON}"
)

if(APPLE)
  enable_language(OBJCXX)
  target_sources(RLyehPnakoticApp PRIVATE WindowAspectRatio.mm)
  target_link_libraries(RLyehPnakoticApp PRIVATE "-framework AppKit")
endif()

add_subdirectory(Pnakotic)
add_subdirectory(PnakoticContent)

qt_add_resources(RLyehPnakoticApp app_assets
  PREFIX "/"
  FILES
    qtquickcontrols2.conf
    "${RLyehPnakotic_APP_ARTWORK}"
    "${RLyehPnakotic_APP_FONT}"
    "${RLyehPnakotic_ASSET_LICENSE}"
    "${RLyehPnakotic_FONT_LICENSE}"
)

target_link_libraries(RLyehPnakoticApp PRIVATE
  RLyeh::Pnakotic
  Pnakoticplugin
  PnakoticContentplugin
  Qt6::Quick
  Qt6::QuickControls2
)

set_target_properties(RLyehPnakoticApp PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
  MACOSX_BUNDLE TRUE
  MACOSX_BUNDLE_BUNDLE_NAME "R'Lyeh Pnakotic"
  MACOSX_BUNDLE_GUI_IDENTIFIER dev.rlyeh.pnakotic
  MACOSX_BUNDLE_ICON_FILE cryptex.icns
  WIN32_EXECUTABLE TRUE
)

target_include_directories(RLyehPnakoticApp PRIVATE "${PNAKOTIC_GENERATED_DIR}")

if(APPLE)
  unset(PNAKOTIC_BUNDLE_VERSION_RUN_RESULT CACHE)
  unset(PNAKOTIC_BUNDLE_VERSION_COMPILE_RESULT CACHE)
  try_run(PNAKOTIC_BUNDLE_VERSION_RUN_RESULT PNAKOTIC_BUNDLE_VERSION_COMPILE_RESULT
    "${PROJECT_BINARY_DIR}/bundle-version-probe"
    "${PROJECT_SOURCE_DIR}/cmake/PnakoticBundleVersion.cpp"
    CMAKE_FLAGS "-DCMAKE_CXX_STANDARD:STRING=20" "-DCMAKE_CXX_STANDARD_REQUIRED:BOOL=ON"
    COMPILE_DEFINITIONS "-I${PROJECT_SOURCE_DIR}/include" "-I${PNAKOTIC_GENERATED_DIR}"
    RUN_OUTPUT_VARIABLE PNAKOTIC_BUNDLE_VERSION
  )
  if(NOT PNAKOTIC_BUNDLE_VERSION_COMPILE_RESULT OR
     NOT PNAKOTIC_BUNDLE_VERSION_RUN_RESULT EQUAL 0)
    message(FATAL_ERROR "Could not read Pnakotic version for macOS bundle metadata")
  endif()
  set_target_properties(RLyehPnakoticApp PROPERTIES
    MACOSX_BUNDLE_SHORT_VERSION_STRING "${PNAKOTIC_BUNDLE_VERSION}"
    MACOSX_BUNDLE_BUNDLE_VERSION "${PNAKOTIC_BUNDLE_VERSION}"
  )
endif()

install(TARGETS RLyehPnakoticApp
  BUNDLE DESTINATION .
  RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
  COMPONENT RLyehPnakoticApp
)
