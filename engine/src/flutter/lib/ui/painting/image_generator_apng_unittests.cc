// Copyright 2013 The Flutter Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "flutter/lib/ui/painting/image_generator_apng.h"

#include <array>

#include "flutter/shell/common/shell_test.h"
#include "flutter/testing/testing.h"

namespace flutter {
namespace testing {

TEST(APNGImageGeneratorTest, ComputesFrameBufferLayoutWithoutSignedOverflow) {
  const SkImageInfo frame_info = SkImageInfo::MakeN32Premul(32769, 32768);

  const auto layout = APNGImageGenerator::GetFrameBufferLayout(frame_info);
  ASSERT_TRUE(layout.has_value());
  EXPECT_EQ(layout->row_bytes, static_cast<size_t>(131076));
  EXPECT_EQ(layout->allocation_size, static_cast<size_t>(4295098368ull));
}

TEST_F(ShellTest, RejectsApngFrameThatDoesNotFitDestinationSurface) {
  auto data = OpenFixtureAsSkData("apng_frame_overflow.apng");
  ASSERT_NE(data, nullptr);

  auto generator = APNGImageGenerator::MakeFromData(std::move(data));
  ASSERT_NE(generator, nullptr);

  const SkImageInfo output_info = SkImageInfo::MakeN32Premul(1, 1);
  std::array<uint8_t, 4> pixels = {0, 0, 0, 0};

  EXPECT_FALSE(generator->GetPixels(output_info, pixels.data(),
                                    output_info.minRowBytes(), 0,
                                    std::nullopt));
}

}  // namespace testing
}  // namespace flutter
