# -*- explicit-buffer-name: "CMakeLists.txt<M1-MOBJ/8-10>" -*-
#
# To display executed commands, use:
#     > cmake -DCMAKE_VERBOSE_MAKEFILE:STRING=YES ../src

 cmake_minimum_required(VERSION 2.8.0)
 project(SCHEMATIC)
 
 set (CMAKE_CXX_FLAGS            "-Wall -g" CACHE STRING "C++ Compiler Release options." FORCE)
 set (CMAKE_INSTALL_PREFIX       "../install" )

 find_package(LibXml2 REQUIRED)
 find_package(Qt6     COMPONENTS Widgets Core  REQUIRED)
 #include(${QT_USE_FILE})

 set (CMAKE_AUTOMOC ON )

    include_directories( ${SCHEMATIC_SOURCE_DIR}
                         ${LIBXML2_INCLUDE_DIR}
                       )

                    set( includes     Indentation.h
                                      XmlUtil.h 
                                      Point.h
                                      Box.h
                                      Term.h
                                      Net.h
                                      Instance.h
                                      Node.h
                                      Line.h
                                      Shape.h
                                      Symbol.h
                                      Cell.h
                                      Error.h
                       )

                    set( mocIncludes  SaveCellDialog.h
                                      OpenCellDialog.h
                                      CellWidget.h
                                      CellViewer.h
                                      InstancesWidget.h
                                      InstancesModel.h
                                      CellsLib.h
                                      CellsModel.h

                       )

                    set( cpps         Indentation.cpp
                                      XmlUtil.cpp 
                                      Point.cpp
                                      Box.cpp
                                      Term.cpp
                                      Net.cpp
                                      Instance.cpp
                                      Node.cpp
                                      Line.cpp
                                      Shape.cpp
                                      Symbol.cpp
                                      Cell.cpp
                                      SaveCellDialog.cpp
                                      OpenCellDialog.cpp
                                      InstancesWidget.cpp
                                      InstancesModel.cpp
                                      CellWidget.cpp
                                      CellViewer.cpp
                                      CellsLib.cpp
                                      CellsModel.cpp
                                      Main.cpp
                       )

           #qt4_wrap_cpp( mocCpps      ${mocIncludes} )

         add_executable( mobj_project       ${cpps} ${mocCpps} )
  target_link_libraries( mobj_project       Qt6::Widgets Qt6::Core ${LIBXML2_LIBRARIES} )
                install( TARGETS      mobj_project                     DESTINATION bin )
                install( FILES        ${includes} ${mocIncludes}  DESTINATION include )
