/****************************************************************************
 * Copyright (c) Thomas Retornaz                                            *
 *                                                                          *
 * Distributed under the terms of the BSD 3-Clause License.                 *
 *                                                                          *
 * The full license is in the file LICENSE, distributed with this software. *
 ****************************************************************************/


#ifndef INCLUDE_POUTRE_CONNECTED_FILTER_CONNECTED_FILTER_HPP
#define INCLUDE_POUTRE_CONNECTED_FILTER_CONNECTED_FILTER_HPP

#include <poutre/base/config.hpp>

#ifdef POUTRE_DYNAMIC// defined if POUTRE is compiled as a DLL
#ifdef poutre_connected_filter_EXPORTS// defined if we are building the POUTRE DLL (instead of using it)
#define CF_API MODULE_EXPORT
#else
#define CF_API MODULE_IMPORT
#endif// poutre_connected_filter_EXPORTS
#define CF_LOCAL MODULE_LOCAL
#else// POUTRE_DLL is not defined: this means POUTRE is a static lib.
#define CF_API
#define CF_LOCAL
#endif// POUTRE_DYNAMIC

namespace poutre::cf {
/**
 * @addtogroup poutre_connected_filter_group Connected filters
 * @ingroup image_processing_group
 *@{
 */

//! @} doxygroup: poutre_connected_filter_group
}// namespace poutre::cf


#endif /* INCLUDE_POUTRE_CONNECTED_FILTER_CONNECTED_FILTER_HPP */
