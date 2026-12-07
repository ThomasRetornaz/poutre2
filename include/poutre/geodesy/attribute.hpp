/****************************************************************************
* Copyright (c) Thomas Retornaz                                            *
 *                                                                          *
 * Distributed under the terms of the BSD 3-Clause License.                 *
 *                                                                          *
 * The full license is in the file LICENSE, distributed with this software. *
 ****************************************************************************/

#ifndef POUTRE2_ATTRIBUT_HPP
#define POUTRE2_ATTRIBUT_HPP

#include <poutre/base/config.hpp>
#include <poutre/base/image_interface.hpp>
#include <poutre/geodesy/geodesy.hpp>
#include <poutre/structuring_element/se_types_and_tags.hpp>

namespace poutre::geo {
/**
 * @addtogroup poutre_geodesy_group
 *@{
 */

/*!@brief Area Opening
* These remove connected components (or fill holes) whose area—measured in pixel count—is smaller than a specified threshold λ
* @warning 2D only
*/
GEO_API void area_opening(const IInterface &i_ref,
                          se::Common_NL_SE nl_static,
                          size_t lambda_threshold,
                          IInterface &o_img);

//! @} doxygroup: poutre_geodesy_group
}
#endif// POUTRE2_ATTRIBUT_HPP
