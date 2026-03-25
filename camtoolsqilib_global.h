#pragma once

#include <QtCore/qglobal.h>

#ifndef BUILD_STATIC
# if defined(CAMTOOLSQILIB_LIB)
#  define CAMTOOLSQILIB_EXPORT Q_DECL_EXPORT
# else
#  define CAMTOOLSQILIB_EXPORT Q_DECL_IMPORT
# endif
#else
# define CAMTOOLSQILIB_EXPORT
#endif
