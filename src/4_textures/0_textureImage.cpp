#include "texture_image/0_textureImage.hpp"
#include "1_timeCommands.hpp"
#include "buffers/0_creationBuffers.hpp"
#include <cstdint>
#include <cstring>
#include <glm/vector_relational.hpp>
#include <stdexcept>
#include <string>
#include <vulkan/vulkan_core.h>

#include "buffers/0_creationBuffers.hpp"
#include "vk_context.hpp"

Image::Image(vk_context &ctx) : ctx(ctx) {
  imageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
  imageInfo.imageType = VK_IMAGE_TYPE_2D;
  imageInfo.extent.depth = 1;
  imageInfo.mipLevels = 1;
  imageInfo.arrayLayers = 1;
  imageInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
  imageInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
  imageInfo.samples = VK_SAMPLE_COUNT_1_BIT;
  imageInfo.flags = 0;
}

void Image::create(uint32_t const &width, uint32_t const &height,
                   VkFormat const format, VkImageTiling const tiling,
                   VkImageUsageFlags const usage) {
  isDestroy = false;
  imageInfo.extent.width = static_cast<uint32_t>(width);
  imageInfo.extent.height = static_cast<uint32_t>(height);

  imageInfo.format = format;
  imageInfo.tiling = tiling;

  imageInfo.usage = usage;

  if (vkCreateImage(ctx.device, &imageInfo, nullptr, &image) != VK_SUCCESS)
    throw std::runtime_error("failed to create image!");
}

void Image::destroy() {
  vkDestroyImage(ctx.device, image, nullptr);
  isDestroy = true;
  image = VK_NULL_HANDLE;
}

Image::~Image() {
  if (!isDestroy)
    vkDestroyImage(ctx.device, image, nullptr);
}

ImageDeviceMemory::ImageDeviceMemory(vk_context &ctx) : ctx(ctx) {}

void ImageDeviceMemory::create(VkImage const &image,
                               VkMemoryPropertyFlags const properties) {
  VkMemoryRequirements memRequirements;
  vkGetImageMemoryRequirements(ctx.device, image, &memRequirements);

  VkMemoryAllocateInfo allocInfo{};

  allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
  allocInfo.allocationSize = memRequirements.size;
  allocInfo.memoryTypeIndex =
      findMemoryType(memRequirements.memoryTypeBits, properties, ctx);
  if (vkAllocateMemory(ctx.device, &allocInfo, nullptr, &textureImageMemory) !=
      VK_SUCCESS)
    throw std::runtime_error("failed to allocate image memory!");

  vkBindImageMemory(ctx.device, image, textureImageMemory, 0);
}

ImageDeviceMemory::~ImageDeviceMemory() {
  vkFreeMemory(ctx.device, textureImageMemory, nullptr);
}

TextureImage::TextureImage(vk_context &ctx, std::string const path,
                           VkFormat const format, VkImageTiling const tiling,
                           VkImageUsageFlags const usage,
                           VkMemoryPropertyFlags const properties)
    : ctx(ctx), textureImageMemory(ctx), textureImage(ctx),
      stagingTexture(ctx) {
  stagingTexture.createImage(path);
  textureImage.create(stagingTexture.get_coord().width,
                      stagingTexture.get_coord().height, format, tiling, usage);
  textureImageMemory.create(textureImage.get(), properties);

  transitionImageLayout(textureImage.get(), format, VK_IMAGE_LAYOUT_UNDEFINED,
                        VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, ctx);
  copyBufferToImage(stagingTexture.get(), textureImage.get(),
                    static_cast<uint32_t>(stagingTexture.get_coord().width),
                    static_cast<uint32_t>(stagingTexture.get_coord().height),
                    ctx);
  transitionImageLayout(textureImage.get(), format,
                        VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                        VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL, ctx);

  stagingTexture.destroyStaging();
}

TextureImage::~TextureImage() {}
