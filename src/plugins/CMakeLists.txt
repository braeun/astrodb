
if (SQLite3_FOUND AND BUILD_SQLITE3_DB)
  if(NOT TARGET SQLite3::SQLite3) # CMake < 4.3
    add_library(SQLite3::SQLite3 ALIAS SQLite::SQLite3)
  endif()
  add_subdirectory(sqlite3)
endif()

if (Qt6_FOUND AND BUILD_QT_DB)
  add_subdirectory(qt)
endif()
