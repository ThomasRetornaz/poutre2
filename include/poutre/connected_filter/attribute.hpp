/****************************************************************************
* Copyright (c) Thomas Retornaz                                            *
 *                                                                          *
 * Distributed under the terms of the BSD 3-Clause License.                 *
 *                                                                          *
 * The full license is in the file LICENSE, distributed with this software. *
 ****************************************************************************/

#ifndef POUTRE2_ATTRIBUTE_HPP
#define POUTRE2_ATTRIBUTE_HPP

#include <poutre/base/config.hpp>
#include <poutre/base/image_interface.hpp>
#include <poutre/connected_filter/connected_filter.hpp>
#include <poutre/structuring_element/se_types_and_tags.hpp>

namespace poutre::cf {
/**
 * @addtogroup poutre_connected_filter_group
 *@{
 */

/*!@brief Area Opening
* These remove connected components whose area—measured in pixel count—is smaller than a specified threshold λ
* @warning 2D only
*/
CF_API void area_opening(const IInterface &i_ref,
                          se::Common_NL_SE nl_static,
                          size_t lambda_threshold,
                          IInterface &o_img);

/*!@brief Volume Opening
* Calculates the integral mass of a component.
* Volume is the product of the component's spatial area and its grayscale contrast relative to its parent.
* These operation removes dome with volume smaller than a specified threshold λ
* @warning 2D only
*/
CF_API void volume_opening(const IInterface &i_ref,
                          se::Common_NL_SE nl_static,
                          size_t lambda_threshold,
                          IInterface &o_img);

//! @} doxygroup: poutre_connected_filter_group
}
#endif// POUTRE2_ATTRIBUTE_HPP
