/****************************************************************************
* Copyright (c) Thomas Retornaz                                            *
 *                                                                          *
 * Distributed under the terms of the BSD 3-Clause License.                 *
 *                                                                          *
 * The full license is in the file LICENSE, distributed with this software. *
 ****************************************************************************/
#include <cstddef>
#include <poutre/base/config.hpp>
#include <poutre/base/details/data_structures/image_t.hpp>
#include <poutre/base/image_interface.hpp>
#include <poutre/base/trace.hpp>
#include <poutre/base/types.hpp>
#include <poutre/base/types_traits.hpp>
#include <poutre/connected_filter/attribute.hpp>
#include <poutre/connected_filter/details/attribute_t.hpp>
#include <poutre/structuring_element/se_types_and_tags.hpp>

namespace poutre::cf {

template< std::ptrdiff_t NumDims, poutre::PType P >
void AreaOpeningImageDispatch(const poutre::IInterface &i_ref,
                              poutre::se::Common_NL_SE nl_static,
                              size_t lambda_threshold,
                              poutre::IInterface &o_img)
{
  using ImgType =
    poutre::details::image_t< typename poutre::enum_to_type< poutre::CompoundType::CompoundType_Scalar, P >::type,
                              NumDims >;
  const auto *i_ref_t = dynamic_cast< const ImgType * >(&i_ref);
  if (!i_ref_t) {
    POUTRE_RUNTIME_ERROR("AreaOpeningImageDispatch i_ref downcast fail");
  }
  auto *imgout_t = dynamic_cast< ImgType * >(&o_img);
  if (!imgout_t) {
    POUTRE_RUNTIME_ERROR("AreaOpeningImageDispatch o_img downcast fail");
  }

  poutre::cf::details::t_area_opening(*i_ref_t, nl_static, lambda_threshold, *imgout_t);
}

CF_API void area_opening(const IInterface &i_ref,
                          se::Common_NL_SE nl_static,
                          size_t lambda_threshold,
                          IInterface &o_img)
{
  POUTRE_ENTERING("area_opening");
  switch (i_ref.GetRank()) {
  case 0: {
    POUTRE_RUNTIME_ERROR(R"(area_opening Unsupported number of dims:0)");
  }
  case 1: {
    POUTRE_RUNTIME_ERROR(R"(area_opening Unsupported number of dims:1)");
  }
  case 2: {
    switch (i_ref.GetPType()) {
    case poutre::PType::PType_GrayUINT8: {
      AreaOpeningImageDispatch< 2, poutre::PType::PType_GrayUINT8 >(i_ref, nl_static, lambda_threshold, o_img);
    } break;
    case poutre::PType::PType_GrayINT32: {
      AreaOpeningImageDispatch< 2, poutre::PType::PType_GrayINT32 >(i_ref, nl_static, lambda_threshold, o_img);
    } break;
    case poutre::PType::PType_GrayINT64: {
      AreaOpeningImageDispatch< 2, poutre::PType::PType_GrayINT64 >(i_ref, nl_static, lambda_threshold, o_img);
    } break;
    case poutre::PType::PType_F32: {
      AreaOpeningImageDispatch< 2, poutre::PType::PType_F32 >(i_ref, nl_static, lambda_threshold, o_img);
    } break;
    case poutre::PType::PType_D64: {
      AreaOpeningImageDispatch< 2, poutre::PType::PType_D64 >(i_ref, nl_static, lambda_threshold, o_img);
    } break;
    default: {
      POUTRE_RUNTIME_ERROR("area_opening unsupported PTYPE");
    }
    }
  } break;
  case 3: {
    POUTRE_RUNTIME_ERROR("area_opening Unsupported number of dims 3 ");
    }
  // case 4: {
  //   // ConvertIntoDispatchDims<4>(i_img1, o_img2);
  // } break;
  default: {
    POUTRE_RUNTIME_ERROR("area_opening Unsupported number of dims");
  }
  }
}

template< std::ptrdiff_t NumDims, poutre::PType P >
void VolumeOpeningImageDispatch(const poutre::IInterface &i_ref,
                              poutre::se::Common_NL_SE nl_static,
                              size_t lambda_threshold,
                              poutre::IInterface &o_img)
{
  using ImgType =
    poutre::details::image_t< typename poutre::enum_to_type< poutre::CompoundType::CompoundType_Scalar, P >::type,
                              NumDims >;
  const auto *i_ref_t = dynamic_cast< const ImgType * >(&i_ref);
  if (!i_ref_t) {
    POUTRE_RUNTIME_ERROR("VolumeOpeningImageDispatch i_ref downcast fail");
  }
  auto *imgout_t = dynamic_cast< ImgType * >(&o_img);
  if (!imgout_t) {
    POUTRE_RUNTIME_ERROR("VolumeOpeningImageDispatch o_img downcast fail");
  }

  poutre::cf::details::t_area_opening(*i_ref_t, nl_static, lambda_threshold, *imgout_t);
}

CF_API void volume_opening(const IInterface &i_ref,
                          se::Common_NL_SE nl_static,
                          size_t lambda_threshold,
                          IInterface &o_img)
{
  POUTRE_ENTERING("volume_opening");
  switch (i_ref.GetRank()) {
  case 0: {
    POUTRE_RUNTIME_ERROR(R"(volume_opening Unsupported number of dims:0)");
  }
  case 1: {
    POUTRE_RUNTIME_ERROR(R"(volume_opening Unsupported number of dims:1)");
  }
  case 2: {
    switch (i_ref.GetPType()) {
    case poutre::PType::PType_GrayUINT8: {
      VolumeOpeningImageDispatch< 2, poutre::PType::PType_GrayUINT8 >(i_ref, nl_static, lambda_threshold, o_img);
    } break;
    case poutre::PType::PType_GrayINT32: {
      VolumeOpeningImageDispatch< 2, poutre::PType::PType_GrayINT32 >(i_ref, nl_static, lambda_threshold, o_img);
    } break;
    case poutre::PType::PType_GrayINT64: {
      VolumeOpeningImageDispatch< 2, poutre::PType::PType_GrayINT64 >(i_ref, nl_static, lambda_threshold, o_img);
    } break;
    case poutre::PType::PType_F32: {
      VolumeOpeningImageDispatch< 2, poutre::PType::PType_F32 >(i_ref, nl_static, lambda_threshold, o_img);
    } break;
    case poutre::PType::PType_D64: {
      VolumeOpeningImageDispatch< 2, poutre::PType::PType_D64 >(i_ref, nl_static, lambda_threshold, o_img);
    } break;
    default: {
      POUTRE_RUNTIME_ERROR("volume_opening unsupported PTYPE");
    }
    }
  } break;
  case 3: {
    POUTRE_RUNTIME_ERROR("volume_opening Unsupported number of dims 3 ");
    }
  // case 4: {
  //   // ConvertIntoDispatchDims<4>(i_img1, o_img2);
  // } break;
  default: {
    POUTRE_RUNTIME_ERROR("volume_opening Unsupported number of dims");
  }
  }
}
}