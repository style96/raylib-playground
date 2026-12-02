#include "collider.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>

namespace playground {
namespace {

struct PixelRange {
  int begin;
  int end; // Exclusive
};

Vec2 GetMaskSize(const ColliderData &collider) {
  if (collider.maskSize.x == 0.0f && collider.maskSize.y == 0.0f) {
    return {collider.bounds.width, collider.bounds.height};
  }
  return collider.maskSize;
}

PixelRange GetPixelRange(double start, double end, int dimension) {
  const double clippedStart = std::max(0.0, start);
  const double clippedEnd = std::min(static_cast<double>(dimension), end);

  if (clippedStart >= clippedEnd) {
    return {0, 0};
  }

  return {static_cast<int>(std::floor(clippedStart)),
          static_cast<int>(std::ceil(clippedEnd))};
}
} // namespace

bool IsValidCollider(const ColliderData &collider) {
  const Rect &bounds = collider.bounds;
  const Vec2 maskSize = GetMaskSize(collider);
  const double width = maskSize.x;
  const double height = maskSize.y;
  constexpr double maxDimension = std::numeric_limits<int>::max();

  if (!std::isfinite(bounds.x) || !std::isfinite(bounds.y) ||
      !std::isfinite(bounds.width) || !std::isfinite(bounds.height) ||
      bounds.width <= 0.0f || bounds.height <= 0.0f ||
      !std::isfinite(width) || !std::isfinite(height) || width < 1.0 ||
      height < 1.0 || width > maxDimension || height > maxDimension ||
      std::trunc(width) != width || std::trunc(height) != height) {
    return false;
  }

  const auto maskWidth = static_cast<std::size_t>(width);
  const auto maskHeight = static_cast<std::size_t>(height);
  const auto pixelCount = collider.alphaMask.size();

  return pixelCount / maskWidth == maskHeight && pixelCount % maskWidth == 0;
}
bool CheckCollision(const ColliderData &a, const ColliderData &b) {
  if (!IsValidCollider(a) || !IsValidCollider(b)) {
    return false;
  }

  const Vec2 aMaskSize = GetMaskSize(a);
  const Vec2 bMaskSize = GetMaskSize(b);
  const int aWidth = static_cast<int>(aMaskSize.x);
  const int aHeight = static_cast<int>(aMaskSize.y);
  const int bWidth = static_cast<int>(bMaskSize.x);
  const int bHeight = static_cast<int>(bMaskSize.y);
  const double aPixelWidth = static_cast<double>(a.bounds.width) / aWidth;
  const double aPixelHeight = static_cast<double>(a.bounds.height) / aHeight;
  const double bPixelWidth = static_cast<double>(b.bounds.width) / bWidth;
  const double bPixelHeight = static_cast<double>(b.bounds.height) / bHeight;

  // Express B's origin relative to A's origin.
  const double offsetX = static_cast<double>(b.bounds.x) - a.bounds.x;
  const double offsetY = static_cast<double>(b.bounds.y) - a.bounds.y;
  if (offsetX >= a.bounds.width || offsetX + b.bounds.width <= 0.0 ||
      offsetY >= a.bounds.height || offsetY + b.bounds.height <= 0.0) {
    return false;
  }

  const PixelRange aColumns = GetPixelRange(
      offsetX / aPixelWidth, (offsetX + b.bounds.width) / aPixelWidth, aWidth);
  const PixelRange aRows = GetPixelRange(
      offsetY / aPixelHeight, (offsetY + b.bounds.height) / aPixelHeight, aHeight);

  if (aColumns.begin == aColumns.end || aRows.begin == aRows.end) {
    return false;
  }

  for (int ay = aRows.begin; ay < aRows.end; ++ay) {
    const auto aRowOffset = static_cast<std::size_t>(ay) * aWidth;
    const PixelRange bRows = GetPixelRange(
        (ay * aPixelHeight - offsetY) / bPixelHeight,
        ((ay + 1.0) * aPixelHeight - offsetY) / bPixelHeight, bHeight);

    for (int ax = aColumns.begin; ax < aColumns.end; ++ax) {
      if (a.alphaMask[aRowOffset + ax] == 0) {
        continue;
      }

      const PixelRange bColumns = GetPixelRange(
          (ax * aPixelWidth - offsetX) / bPixelWidth,
          ((ax + 1.0) * aPixelWidth - offsetX) / bPixelWidth, bWidth);

      for (int by = bRows.begin; by < bRows.end; ++by) {
        const auto bRowOffset = static_cast<std::size_t>(by) * bWidth;

        for (int bx = bColumns.begin; bx < bColumns.end; ++bx) {
          if (b.alphaMask[bRowOffset + bx] != 0) {
            return true;
          }
        }
      }
    }
  }

  return false;
}

} // namespace playground
/*
bool isDinoAndObstacleCollided(const playground::Vec2 playerPosition,
                               const playground::Vec2 playerSize,
                               const std::vector<std::uint8_t> &aMask,
                               const std::vector<Obstacle> &obstacles_) {

  const playground::Rect spriteBounds{playerPosition.x, playerPosition.y,
                                      playerSize.x, playerSize.y};
  playground::Rect collidedRec{};
  // Convert world coordinates to mask coordinates
  const int maskWidth = static_cast<int>(spriteBounds.width);
  const int maskHeight = static_cast<int>(spriteBounds.height);
  const float scaleX = maskWidth / spriteBounds.width;
  const float scaleY = maskHeight / spriteBounds.height;
  for (auto &obstacle : obstacles_) {

    const playground::Vec2 position = obstacle.getPosition();
    const playground::Vec2 size = obstacle.getSize();
    const playground::Rect obstacleBounds{position.x, position.y, size.x,
                                          size.y};
    if (Intersects(spriteBounds, obstacleBounds)) {

      collidedRec = GetCollisionRect(spriteBounds, obstacleBounds);

      const int startX =
          std::clamp(static_cast<int>(
                         std::floor((collidedRec.x - spriteBounds.x) * scaleX)),
                     0, maskWidth);

      const int startY =
          std::clamp(static_cast<int>(
                         std::floor((collidedRec.y - spriteBounds.y) * scaleY)),
                     0, maskHeight);

      const int endX = std::clamp(
          static_cast<int>(std::ceil(
              (collidedRec.x + collidedRec.width - spriteBounds.x) * scaleX)),
          0, maskWidth);

      const int endY = std::clamp(
          static_cast<int>(std::ceil(
              (collidedRec.y + collidedRec.height - spriteBounds.y) * scaleY)),
          0, maskHeight);

      for (int y = startY; y < endY; ++y) {
        const size_t rowOffset = static_cast<size_t>(y) * maskWidth;
        for (int x = startX; x < endX; ++x) {

          if (aMask[rowOffset + x] != 0) {
            return true;
          }
        }
      }
    }
  }
  return false;
}

s_PackedAlphaMask CreatePackedAlphaMask(const std::vector<std::uint8_t> &aMask,
                                        const int width, const int height) {
  if (width <= 0 || height <= 0 ||
      aMask.size() != static_cast<std::size_t>(width) * height) {
    throw std::invalid_argument("Invalid alpha mask");
  }
  s_PackedAlphaMask mask;
  mask.width = width;
  mask.height = height;
  mask.wordsPerRow = (static_cast<std::size_t>(width) + 63) / 64;
  mask.data.resize(mask.wordsPerRow * mask.height, 0);
  for (int y = 0; y < height; ++y) {
    const size_t pixelRow = y * width;
    const size_t wordRow = y * mask.wordsPerRow;
    for (int x = 0; x < width; ++x) {
      if (aMask[pixelRow + x] == 0) {
        continue;
      }
      const std::size_t wordindex = wordRow + x / 64;
      const int bitindex = x % 64;
      mask.data[wordindex] |= std::uint64_t{1} << bitindex;
    }
  }
  return mask;
}

bool CheckPackedIntersection(const s_PackedAlphaMask &mask, const int startX,
                             const int startY, const int endX, const int endY) {
  // Requires a valid mask and clamped coordinates.
  if (startX >= endX || startY >= endY) {
    return false;
  }
  constexpr std::uint64_t ALL_BITS = ~std::uint64_t{0};
  const std::size_t firstWord = startX / 64;
  const std::size_t lastWord = (endX - 1) / 64;
  const std::uint64_t firstMask = ALL_BITS << (startX % 64);
  const std::uint64_t lastMask = ALL_BITS >> (63 - ((endX - 1) % 64));
  if (firstWord == lastWord) {
    const std::uint64_t intersectionMask = firstMask & lastMask;
    for (int y = startY; y < endY; ++y) {
      const std::size_t index = y * mask.wordsPerRow + firstWord;
      if ((mask.data[index] & intersectionMask) != 0) {
        return true;
      }
    }
    return false;
  }

  // Intersection spans multiple words.
  for (int y = startY; y < endY; ++y) {
    const std::size_t rowOffset = y * mask.wordsPerRow;

    // first spatial word
    if ((mask.data[rowOffset + firstWord] & firstMask) != 0) {
      return true;
    }

    // Fully covered words.
    for (std::size_t word = firstWord + 1; word < lastWord; ++word) {

      if (mask.data[rowOffset + word] != 0) {
        return true;
      }
    }

    // Last partial word.
    if ((mask.data[rowOffset + lastWord] & lastMask) != 0) {
      return true;
    }
  }
  return false;
}

bool isDinoAndObstacleCollidedPacked(const playground::Vec2 playerPosition,
                                     const playground::Vec2 playerSize,
                                     const s_PackedAlphaMask &mask,
                                     const std::vector<Obstacle> &obstacles_) {

  if (mask.width <= 0 || mask.height <= 0 || playerSize.x <= 0.0f ||
      playerSize.y <= 0.0f) {
    return false;
  }

  const playground::Rect spriteBounds{playerPosition.x, playerPosition.y,
                                      playerSize.x, playerSize.y};

  const float scaleX = mask.width / spriteBounds.width;
  const float scaleY = mask.height / spriteBounds.height;

  for (const auto &obstacle : obstacles_) {

    const playground::Vec2 position = obstacle.getPosition();
    const playground::Vec2 size = obstacle.getSize();

    const playground::Rect obstacleBounds{position.x, position.y, size.x,
                                          size.y};

    // Broad-phase collision detection.
    if (!Intersects(spriteBounds, obstacleBounds)) {
      continue;
    }

    const playground::Rect intersection =
        GetCollisionRect(spriteBounds, obstacleBounds);
    const float localX = intersection.x - spriteBounds.x;
    const float localY = intersection.y - spriteBounds.y;

    const int startX = std::clamp(static_cast<int>(std::floor(localX * scaleX)),
                                  0, mask.width);

    const int startY = std::clamp(static_cast<int>(std::floor(localY * scaleY)),
                                  0, mask.height);

    const int endX = std::clamp(
        static_cast<int>(std::ceil((localX + intersection.width) * scaleX)), 0,
        mask.width);

    const int endY = std::clamp(
        static_cast<int>(std::ceil((localY + intersection.height) * scaleY)), 0,
        mask.height);

    // Narrow-phase collision detection.
    if (CheckPackedIntersection(mask, startX, startY, endX, endY)) {
      return true;
    }
  }

  return false;
}
*/
