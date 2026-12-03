#include "vk_context.hpp"
#include <vulkan/vulkan_core.h>
#ifndef TEXTUREIMAGEVIEW_HPP
#include "setup/6_imageViews.hpp"
#include <vulkan/vulkan.h>
#define TEXTUREIMAGEVIEW_HPP


class TextureImageView {
public:
	TextureImageView(vk_context &, VkImage, VkFormat);
	ImageView &get() { return imageView; }
	~TextureImageView();

private:
	vk_context &ctx;
	ImageView imageView;
};

class TextureSampler {
public:
	TextureSampler(vk_context &);
	VkSampler &get() { return textureSampler; }
	~TextureSampler();

private:
	vk_context &ctx;
	VkSampler textureSampler;

};

#endif
