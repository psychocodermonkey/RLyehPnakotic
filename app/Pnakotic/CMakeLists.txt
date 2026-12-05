set_source_files_properties(Constants.qml PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

qt_add_library(Pnakotic STATIC)
qt_add_qml_module(Pnakotic
  URI Pnakotic
  VERSION 1.0
  QML_FILES
    Constants.qml
)
