#include "setup/6_imageViews.hpp"
#include <cstdint>
#include <stdexcept>
#include <vulkan/vulkan_core.h>

ImageView::ImageView(vk_context &ctx) : ctx(ctx) {}

ImageView::ImageView(ImageView &&move) noexcept
    : ctx(move.ctx), imageView(move.imageView) {}

void ImageView::create(const VkImage image, const VkFormat format, const VkImageAspectFlags aspectFlags) {
  isDestroy = false;
  VkImageViewCreateInfo viewInfo{};
  viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
  viewInfo.image = image;
  viewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
  viewInfo.format = format;
  viewInfo.subresourceRange.baseMipLevel = 0;
  viewInfo.subresourceRange.levelCount = 1;
  viewInfo.subresourceRange.baseArrayLayer = 0;
  viewInfo.subresourceRange.layerCount = 1;
	viewInfo.subresourceRange.aspectMask = aspectFlags;
  viewInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
  viewInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
  viewInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
  viewInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;

  if (vkCreateImageView(ctx.device, &viewInfo, nullptr, &imageView) !=
      VK_SUCCESS)
    throw std::runtime_error("failed to create texture image view!");
}

void ImageView::destroy() {
  vkDestroyImageView(ctx.device, imageView, nullptr);
  isDestroy = true;
  imageView = VK_NULL_HANDLE;
}

ImageView::~ImageView() {
  if (!isDestroy)
    destroy();
}

void ImageViews::createImageViews(const std::vector<VkImage> &swapChainImages,
                                  const VkFormat swapChainImageFormat) {
  swapChainImageViews.reserve(swapChainImages.size());

  for (uint32_t i = 0; i < swapChainImages.size(); i++) {
    swapChainImageViews.emplace_back(ctx);
    swapChainImageViews[i].create(swapChainImages[i], swapChainImageFormat, VK_IMAGE_ASPECT_COLOR_BIT);
  }
}

ImageViews::ImageViews(vk_context &ctx,
                       const std::vector<VkImage> &swapChainImages,
                       const VkFormat swapChainImageFormat)
    : ctx(ctx) {
  createImageViews(swapChainImages, swapChainImageFormat);
}

void ImageViews::cleanup() {
  for (uint32_t i = 0; i < swapChainImageViews.size(); i++) {
    swapChainImageViews[i].destroy();
  }
}

ImageViews::~ImageViews() { cleanup(); }
