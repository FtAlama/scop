#include "texture_image/2_textureImageView.hpp"
#include "vk_context.hpp"
#include <vulkan/vulkan_core.h>


TextureImageView::TextureImageView(vk_context &ctx, VkImage image,
                                   VkFormat format)
    : ctx(ctx), imageView(ctx) {
  imageView.create(image, format);
}
