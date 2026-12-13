# CheckOptionsSorted.cmake
# check_options_sorted(<file>): fail configuration if the X(...) option strings
# in <file> are not in strictly ascending strcmp order (required by bsearch).
function(check_options_sorted file)
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${file}")
  file(READ "${file}" content)
  string(REGEX MATCHALL "X\\([^,]*,[ \t]*\"[^\"]*\"" entries "${content}")
  set(prev "")
  foreach(entry IN LISTS entries)
    string(REGEX REPLACE "^.*\"([^\"]*)\"$" "\\1" cur "${entry}")
    if(NOT prev STREQUAL "" AND NOT prev STRLESS cur)
      message(FATAL_ERROR "${file}: \"${cur}\" is out of order or duplicated (after \"${prev}\"); list must be sorted for bsearch")
    endif()
    set(prev "${cur}")
  endforeach()
endfunction()