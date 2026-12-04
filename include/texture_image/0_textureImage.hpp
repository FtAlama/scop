#ifndef TEXTUREIMAGE_HPP

#define TEXTUREIMAGE_HPP

#include "buffers/0_creationBuffers.hpp"
#include "vk_context.hpp"
#include <string>
#include <vulkan/vulkan_core.h>
#include "setup/6_imageViews.hpp"

class ImageDeviceMemory {
public:
  ImageDeviceMemory(vk_context &);
  ~ImageDeviceMemory();
  const VkDeviceMemory &get() const { return textureImageMemory; }
  void create(VkImage const &, VkMemoryPropertyFlags const);

private:
  vk_context &ctx;
  VkDeviceMemory textureImageMemory = VK_NULL_HANDLE;
};

class TextureImage {
public:
  TextureImage(vk_context &, std::string const, VkFormat const,
               VkImageTiling const, VkImageUsageFlags const,
               VkMemoryPropertyFlags const);
  const VkImage &get() const { return textureImage.get(); }
  ~TextureImage();

private:
  vk_context &ctx;
  ImageDeviceMemory textureImageMemory;
  Image textureImage;
  StagingBuffer stagingTexture;
};

#endif
