#include "collider.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <stdexcept>
#include <vector>

bool isDinoAndObstacleCollided(const Vector2 playerPosition,
                               const Vector2 playerSize,
                               const std::vector<std::uint8_t> &aMask,
                               const std::vector<Obstacle> &obstacles_) {

  const Rectangle spriteBounds{playerPosition.x, playerPosition.y, playerSize.x,
                               playerSize.y};
  Rectangle collidedRec{};
  // Convert world coordinates to mask coordinates
  const int maskWidth = static_cast<int>(spriteBounds.width);
  const int maskHeight = static_cast<int>(spriteBounds.height);
  const float scaleX = maskWidth / spriteBounds.width;
  const float scaleY = maskHeight / spriteBounds.height;
  for (auto &obstacle : obstacles_) {

    const Vector2 position = obstacle.getPosition();
    const Vector2 size = obstacle.getSize();
    const Rectangle obstacleBounds{position.x, position.y, size.x, size.y};
    if (CheckCollisionRecs(spriteBounds, obstacleBounds)) {

      collidedRec = GetCollisionRec(spriteBounds, obstacleBounds);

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
    const std::size_t pixelRow = static_cast<std::size_t>(y) * width;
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
  const auto *row = mask.data.data() + startY * mask.wordsPerRow;
  if (firstWord == lastWord) {
    const std::uint64_t intersectionMask = firstMask & lastMask;
    if ((row[firstWord] & intersectionMask) != 0) {
      return true;
    }
    row += mask.wordsPerRow;
    int rows = endY - startY - 1;

    if (mask.wordsPerRow == 1) {
      // One word per row: merge four contiguous rows before testing.
      for (; rows >= 4; rows -= 4, row += 4) {
        const std::uint64_t occupied = row[0] | row[1] | row[2] | row[3];
        if ((occupied & intersectionMask) != 0) {
          return true;
        }
      }
    }
    for (; rows > 0; --rows, row += mask.wordsPerRow) {
      if ((row[firstWord] & intersectionMask) != 0) {
        return true;
      }
    }
    return false;
  }

  // Intersection spans multiple words.
  for (int y = startY; y < endY; ++y, row += mask.wordsPerRow) {
    const std::uint64_t edgeBits =
        (row[firstWord] & firstMask) | (row[lastWord] & lastMask);
    if (edgeBits != 0) {
      return true;
    }

    // Fully covered words.
    for (std::size_t word = firstWord + 1; word < lastWord; ++word) {

      if (row[word] != 0) {
        return true;
      }
    }
  }
  return false;
}

bool isDinoAndObstacleCollidedPacked(const Vector2 playerPosition,
                                     const Vector2 playerSize,
                                     const s_PackedAlphaMask &mask,
                                     const std::vector<Obstacle> &obstacles_) {

  if (mask.width <= 0 || mask.height <= 0 || playerSize.x <= 0.0f ||
      playerSize.y <= 0.0f) {
    return false;
  }

  const float spriteRight = playerPosition.x + playerSize.x;
  const float spriteBottom = playerPosition.y + playerSize.y;

  for (const auto &obstacle : obstacles_) {
    const Rectangle bounds = obstacle.getBounds();
    const float obstacleRight = bounds.x + bounds.width;
    if (spriteRight <= bounds.x || obstacleRight <= playerPosition.x) {
      continue;
    }
    const float obstacleBottom = bounds.y + bounds.height;
    if (spriteBottom <= bounds.y || obstacleBottom <= playerPosition.y) {
      continue;
    }

    const float left = std::max(playerPosition.x, bounds.x);
    const float top = std::max(playerPosition.y, bounds.y);
    const float right = std::min(spriteRight, obstacleRight);
    const float bottom = std::min(spriteBottom, obstacleBottom);
    if (!(left < right && top < bottom)) {
      continue;
    }

    const float scaleX = mask.width / playerSize.x;
    const float scaleY = mask.height / playerSize.y;
    const float localX = left - playerPosition.x;
    const float localY = top - playerPosition.y;
    const float overlapWidth = right - left;
    const float overlapHeight = bottom - top;

    const int startX = std::clamp(static_cast<int>(std::floor(localX * scaleX)),
                                  0, mask.width);

    const int startY = std::clamp(static_cast<int>(std::floor(localY * scaleY)),
                                  0, mask.height);

    const int endX = std::clamp(
        static_cast<int>(std::ceil((localX + overlapWidth) * scaleX)), 0,
        mask.width);

    const int endY = std::clamp(
        static_cast<int>(std::ceil((localY + overlapHeight) * scaleY)), 0,
        mask.height);

    // Narrow-phase collision detection.
    if (CheckPackedIntersection(mask, startX, startY, endX, endY)) {
      return true;
    }
  }

  return false;
}
