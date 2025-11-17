#pragma once

#ifndef COORDSPACE_HAS_FORMAT
#  if defined(__has_include)
#    if __has_include(<format>)
#      include <format>
#      define COORDSPACE_HAS_FORMAT 1
#    else
#      define COORDSPACE_HAS_FORMAT 0
#    endif
#  else
#    include <format>
#    define COORDSPACE_HAS_FORMAT 1
#  endif
#endif
