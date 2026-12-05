qt_add_library(PnakoticContent STATIC)
qt_add_qml_module(PnakoticContent
  URI PnakoticContent
  VERSION 1.0
  QML_FILES
    App.qml
    Screen01.ui.qml
  RESOURCES
    fonts/Metamorphous-Regular.ttf
    images/vaulketh-cryptex.png
)
