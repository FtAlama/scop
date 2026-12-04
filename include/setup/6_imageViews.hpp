#ifndef IMAGE_VIEWS_HPP

#define IMAGE_VIEWS_HPP

#include "vk_context.hpp"
#include <cstdint>
#include <vector>
#include <vulkan/vulkan_core.h>

class Image {
public:
  Image(vk_context &);
  ~Image();
  const VkImage &get() const { return image; }
  void create(uint32_t const &, uint32_t const &, VkFormat const, VkImageTiling const,
              VkImageUsageFlags const);
	void destroy();

private:
  vk_context &ctx;
  VkImage image = VK_NULL_HANDLE;
  VkImageCreateInfo imageInfo{};
	bool isDestroy = false;
};

class ImageView {
public:
  ImageView(vk_context &);
	ImageView(const ImageView &) = delete;
	ImageView& operator=(const ImageView &) = delete;
	ImageView(ImageView &&) noexcept;
  void create(const VkImage, const VkFormat, const VkImageAspectFlags);
  const VkImageView &get() const { return imageView; }
	void destroy();
  ~ImageView();

private:
  vk_context &ctx;
  VkImageView imageView = VK_NULL_HANDLE;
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
