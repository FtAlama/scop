#ifndef IMAGE_VIEWS_HPP

#define IMAGE_VIEWS_HPP

#include "vk_context.hpp"
#include <vector>
#include <vulkan/vulkan_core.h>

class ImageView {
public:
  ImageView(vk_context &);
	ImageView(const ImageView &) = delete;
	ImageView& operator=(const ImageView &) = delete;
	ImageView(ImageView &&) noexcept;
  void create(const VkImage, const VkFormat);
  const VkImageView &get() const { return textureImageView; }
	void destroy();
  ~ImageView();

private:
  vk_context &ctx;
  VkImageView textureImageView = VK_NULL_HANDLE;
	bool isDestroy = false;
};

class ImageViews {
public:
  ImageViews(vk_context &, const std::vector<VkImage> &, const VkFormat);
  void createImageViews(const std::vector<VkImage> &, const VkFormat);
  void destroyImageViews(VkDevice &);
  const std::vector<ImageView> &get() const { return swapChainImageViews; }
  void cleanup();
  ~ImageViews();

private:
  vk_context &ctx;
  std::vector<ImageView> swapChainImageViews;
};

#endif
