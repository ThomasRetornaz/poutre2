/****************************************************************************
 * Copyright (c) Thomas Retornaz                                            *
 *                                                                          *
 * Distributed under the terms of the BSD 3-Clause License.                 *
 *                                                                          *
 * The full license is in the file LICENSE, distributed with this software. *
 ****************************************************************************/


#ifndef INCLUDE_POUTRE_LEVELING
#define INCLUDE_POUTRE_LEVELING

#include <poutre/base/config.hpp>
#include <poutre/base/image_interface.hpp>
#include <poutre/connected_filter/connected_filter.hpp>
#include <poutre/structuring_element/se_types_and_tags.hpp>

namespace poutre::cf {
/**
 * @addtogroup poutre_connected_filter_group
 *@{
 */

/*!@brief Low leveling
*
A function g is a lower leveling of a function f if and only if
for any couple of neighbouring pixels (p, q) g(p)<g(q)->g(p)>=f
This algorithm modify marker to become a low_leveling of ref
*/
CF_API void low_leveling(const IInterface &i_ref, const IInterface &i_marker, se::Common_NL_SE nl_static,
                          IInterface &o_img);

/*!@brief High leveling
*
A function g is a upper leveling of a function f if and only if
for any couple of neighbouring pixels (p, q) g(p)>g(q)->g(p)<=f
This algorithm modify marker to become a high_leveling of ref
*/
CF_API void high_leveling(const IInterface &i_ref, const IInterface &i_marker, se::Common_NL_SE nl_static,
                           IInterface &o_img);

/*!@brief leveling
*
A function g is a leveling of a function f if and only if it is both an upper and a lower leveling of the function f
This algorithm modify g (a copy of the marker) to become a leveling of f (the ref)
*/
CF_API void leveling(const IInterface &i_ref, const IInterface &i_marker, se::Common_NL_SE nl_static,
                      IInterface &o_img);

//! @} doxygroup: poutre_connected_filter_group
}// namespace poutre::geo


#endif /* INCLUDE_POUTRE_LEVELING */
