/**
 * @file octree.hpp
 * @brief Octree colour quantisation.
 *
 * Pixels are inserted into an 8-way tree indexed by the high bits of each
 * channel; each node accumulates the sum and count of its subtree. While the
 * number of leaves exceeds the requested palette size the deepest internal
 * nodes are collapsed, so the palette adapts to colour density.
 *
 * The tree stops at 64 levels per channel (6 bits) to bound memory: a full
 * tree then has at most 262144 nodes regardless of image size.
 */

#pragma once

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <colorcpp/algorithms/quantize/palette.hpp>
#include <vector>

namespace colorcpp::algorithms::quantize {

namespace details {

inline constexpr int kOctreeDepth = 6;  ///< Bits used per channel (64 levels).

struct octree_node {
  std::array<int, 8> child{{-1, -1, -1, -1, -1, -1, -1, -1}};
  std::uint64_t count = 0;
  std::uint64_t r_sum = 0;
  std::uint64_t g_sum = 0;
  std::uint64_t b_sum = 0;
  int depth = 0;

  bool is_leaf() const noexcept { return child[0] < 0; }
};

inline int octree_branch(const core::rgb8_t& c, int depth) {
  const int shift = 7 - depth;
  const int r = (static_cast<int>(c.r()) >> shift) & 1;
  const int g = (static_cast<int>(c.g()) >> shift) & 1;
  const int b = (static_cast<int>(c.b()) >> shift) & 1;
  return (r << 2) | (g << 1) | b;
}

}  // namespace details

/**
 * @brief Generate a palette with octree quantisation.
 *
 * @param pixels Row-major 8-bit sRGB pixels.
 * @param count  Number of pixels.
 * @param colors Desired palette size.
 * @return Palette ordered by descending population, or empty when there is nothing to do.
 */
inline palette_t octree(const core::rgb8_t* pixels, std::size_t count, std::size_t colors) {
  if (pixels == nullptr || count == 0 || colors == 0) return {};

  std::vector<details::octree_node> nodes;
  nodes.reserve(4096);
  nodes.push_back(details::octree_node{});

  for (std::size_t i = 0; i < count; ++i) {
    const core::rgb8_t& c = pixels[i];
    std::size_t index = 0;
    nodes[0].count += 1;
    nodes[0].r_sum += c.r();
    nodes[0].g_sum += c.g();
    nodes[0].b_sum += c.b();
    for (int depth = 0; depth < details::kOctreeDepth; ++depth) {
      const int branch = details::octree_branch(c, depth);
      int next = nodes[index].child[static_cast<std::size_t>(branch)];
      if (next < 0) {
        next = static_cast<int>(nodes.size());
        nodes[index].child[static_cast<std::size_t>(branch)] = next;
        {
          details::octree_node node;
          node.depth = depth + 1;
          nodes.push_back(node);
        }
      }
      index = static_cast<std::size_t>(next);
      nodes[index].count += 1;
      nodes[index].r_sum += c.r();
      nodes[index].g_sum += c.g();
      nodes[index].b_sum += c.b();
    }
  }

  // Count leaves in the current subtree rooted at @p index.
  auto subtree_leaves = [&nodes](std::size_t index) {
    std::uint64_t total = 0;
    std::vector<std::size_t> stack{index};
    while (!stack.empty()) {
      const std::size_t i = stack.back();
      stack.pop_back();
      if (nodes[i].is_leaf()) {
        ++total;
      } else {
        for (int c : nodes[i].child) {
          if (c >= 0) stack.push_back(static_cast<std::size_t>(c));
        }
      }
    }
    return total;
  };

  std::uint64_t leaves = subtree_leaves(0);
  while (leaves > colors) {
    // Collapse the deepest internal node with the smallest population.
    std::size_t best = nodes.size();
    int best_depth = -1;
    for (std::size_t i = 0; i < nodes.size(); ++i) {
      if (nodes[i].is_leaf()) continue;
      const int depth = nodes[i].depth;
      if (depth > best_depth ||
          (depth == best_depth && (best == nodes.size() || nodes[i].count < nodes[best].count))) {
        best_depth = depth;
        best = i;
      }
    }
    if (best == nodes.size()) break;
    const std::uint64_t removed = subtree_leaves(best);
    for (int& c : nodes[best].child) c = -1;
    leaves -= (removed > 0 ? removed - 1 : 0);
  }

  std::vector<std::size_t> leaf_indices;
  {
    std::vector<std::size_t> stack{0};
    while (!stack.empty()) {
      const std::size_t i = stack.back();
      stack.pop_back();
      if (nodes[i].is_leaf()) {
        if (nodes[i].count > 0) leaf_indices.push_back(i);
      } else {
        for (int c : nodes[i].child) {
          if (c >= 0) stack.push_back(static_cast<std::size_t>(c));
        }
      }
    }
  }
  std::sort(leaf_indices.begin(), leaf_indices.end(), [&nodes](std::size_t a, std::size_t b) {
    if (nodes[a].count != nodes[b].count) return nodes[a].count > nodes[b].count;
    return a < b;
  });

  palette_t palette;
  palette.reserve(std::min(leaf_indices.size(), colors));
  for (std::size_t i = 0; i < leaf_indices.size() && palette.size() < colors; ++i) {
    const auto& node = nodes[leaf_indices[i]];
    const double n = static_cast<double>(node.count);
    palette.push_back(to_rgb8(static_cast<float>(static_cast<double>(node.r_sum) / n),
                              static_cast<float>(static_cast<double>(node.g_sum) / n),
                              static_cast<float>(static_cast<double>(node.b_sum) / n)));
  }
  return palette;
}

/** @brief Octree quantisation over an image view. */
inline palette_t octree(const image_view& image, std::size_t colors) {
  return octree(image.data, image.size(), colors);
}

}  // namespace colorcpp::algorithms::quantize
