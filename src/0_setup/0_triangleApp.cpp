#include "setup/0_triangleApplication.hpp"
#include <GLFW/glfw3.h>
#include <cstdint>
#include <stdexcept>
#include <vector>
#include <vulkan/vulkan_core.h>

void TriangleApplication::initVulkan() {
  window.emplace(WIDTH, HEIGHT, "Scop");
  if (!window)
    throw std::runtime_error("failed to create GLFW window");
  glfwSetWindowUserPointer(window->get(), this);

  instance.emplace(ctx, layers);
  layers.setupDebugMessenger(ctx.instance);
  win_surface.emplace(ctx, window->get());
  vk_Pdevice.emplace(ctx);
  vk_Ldevice.emplace(ctx);
  swapchain.emplace(ctx, window->get());
  imageView.emplace(ctx, swapchain->images(), swapchain->imageFormat());
  renderPass.emplace(ctx, swapchain->imageFormat());
  descriptorSetLayout.emplace(ctx);
  graphicsPipeline.emplace(ctx, renderPass->get(), descriptorSetLayout->get());
  commandPool.emplace(ctx);

  depthResources.emplace(ctx, swapchain->extent().width,
                         swapchain->extent().height);
  framebuffers.emplace(ctx, imageView->get(), renderPass->get(),
                       swapchain->extent(), depthResources->getImageView());
  textureImage.emplace(ctx, "textures/vulcain.jpg", VK_FORMAT_R8G8B8A8_SRGB,
                       VK_IMAGE_TILING_OPTIMAL,
                       VK_IMAGE_USAGE_TRANSFER_DST_BIT |
                           VK_IMAGE_USAGE_SAMPLED_BIT,
                       VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
  textureImageView.emplace(ctx, textureImage->get(), VK_FORMAT_R8G8B8A8_SRGB);
  textureSampler.emplace(ctx);

  meshBuffer.emplace(ctx);
  uniformBuffers.emplace(ctx, swapchain->images().size());
  descriptorPool.emplace(ctx, swapchain->images().size());
  descriptorSets.emplace(ctx, descriptorSetLayout->get(),
                         swapchain->images().size(), descriptorPool->get(),
                         uniformBuffers->get(), textureImageView->get(),
                         textureSampler->get());

  commandBuffer.emplace(ctx, commandPool->get());
  syncObjects.emplace(ctx, swapchain->images().size());
}

void TriangleApplication::mainLoop() {
  while (!window->shouldClose()) {
    glfwPollEvents();
    drawFrame();
  }
  vkDeviceWaitIdle(ctx.device);
}

void TriangleApplication::drawFrame() {
  const frame_flight &frames = syncObjects->framesFlight()[current_frame];
  vkWaitForFences(ctx.device, 1, &frames.inFlightFence, VK_TRUE, UINT64_MAX);

  uint32_t imageIndex;
  VkResult result = vkAcquireNextImageKHR(
      ctx.device, swapchain->get(), UINT64_MAX, frames.imageAvailableSemaphore,
      VK_NULL_HANDLE, &imageIndex);

  if (result == VK_ERROR_OUT_OF_DATE_KHR) {
    recreateSwapChain();
    return;
  }
  if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR)
    throw std::runtime_error("failed to acquire swap chain image!");

  uniformBuffers->updateUniformBuffer(current_frame, swapchain->extent());

  vkResetFences(ctx.device, 1, &frames.inFlightFence);

  VkCommandBuffer commandBuf = commandBuffer->get()[current_frame];
  vkResetCommandBuffer(commandBuf, 0);
  commandBuffer->recordCommandBuffer(
      commandBuf, framebuffers->get()[imageIndex], renderPass->get(),
      swapchain->extent(), graphicsPipeline->get(), meshBuffer->get(),
      descriptorSets->get(), graphicsPipeline->pipelineLay(), current_frame);

  VkSubmitInfo submitInfo{};
  submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
  VkSemaphore waitSemaphores[] = {frames.imageAvailableSemaphore};
  VkPipelineStageFlags waitStages[] = {
      VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT};
  submitInfo.waitSemaphoreCount = 1;
  submitInfo.pWaitSemaphores = waitSemaphores;
  submitInfo.pWaitDstStageMask = waitStages;

  submitInfo.commandBufferCount = 1;
  submitInfo.pCommandBuffers = &commandBuf;

  VkSemaphore signalSemaphores[] = {syncObjects->renderFinished(imageIndex)};
  submitInfo.signalSemaphoreCount = 1;
  submitInfo.pSignalSemaphores = signalSemaphores;

  if (vkQueueSubmit(ctx.graphicsQueue, 1, &submitInfo, frames.inFlightFence) !=
      VK_SUCCESS)
    throw std::runtime_error("failed to submit draw command buffer!");

  VkPresentInfoKHR presentInfo{};
  presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
  presentInfo.waitSemaphoreCount = 1;
  presentInfo.pWaitSemaphores = signalSemaphores;
  VkSwapchainKHR swapchains[] = {swapchain->get()};
  presentInfo.swapchainCount = 1;
  presentInfo.pSwapchains = swapchains;
  presentInfo.pImageIndices = &imageIndex;
  presentInfo.pResults = nullptr;

  result = vkQueuePresentKHR(ctx.presentQueue, &presentInfo);
  if (result == VK_ERROR_OUT_OF_DATE_KHR || result == VK_SUBOPTIMAL_KHR ||
      framebufferResized) {
    recreateSwapChain();
  }
  current_frame = (current_frame + 1) % MAX_FRAMES_IN_FLIGHT;
}

void TriangleApplication::cleanupSwapChain() {
  swapchain->cleanup();
  imageView->cleanup();
  framebuffers->cleanup();
}

void TriangleApplication::recreateSwapChain() {
  int width = 0, height = 0;
  glfwGetFramebufferSize(window->get(), &width, &height);
  while (width == 0 || height == 0) {
    glfwWaitEvents();
    glfwGetFramebufferSize(window->get(), &width, &height);
    if (window->shouldClose())
      return;
  }

  vkDeviceWaitIdle(ctx.device);

  cleanupSwapChain();
  swapchain->createSwapChain(window->get());
  syncObjects->recreateRenderFinished();
  imageView->createImageViews(swapchain->images(), swapchain->imageFormat());
	depthResources->create(swapchain->extent().width, swapchain->extent().height);
  framebuffers->createFramebuffers(imageView->get(), renderPass->get(),
                                   swapchain->extent(),
                                   depthResources->getImageView());
  framebufferResized = false;
}

Instance::Instance(vk_context &ctx, ValidationLayers &layers) : ctx(ctx) {
  if (enableValidationLayers && !layers.checkValidationSupport()) {
    throw std::runtime_error("validation layers request, but not available!");
  }
  VkApplicationInfo appInfo{};
  VkInstanceCreateInfo createInfo{};

  appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
  appInfo.pApplicationName = "Hello Triangle";
  appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
  appInfo.pEngineName = "No Engine";
  appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
  appInfo.apiVersion = VK_API_VERSION_1_3;

  createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
  createInfo.pApplicationInfo = &appInfo;
#if __APPLE__
  createInfo.flags |= VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR;
#endif
  auto extensions = layers.getRequiredExtensions();
  createInfo.enabledExtensionCount = static_cast<uint32_t>(extensions.size());
  createInfo.ppEnabledExtensionNames = extensions.data();

  VkDebugUtilsMessengerCreateInfoEXT debugCreateInfo{};
  if (enableValidationLayers) {
    createInfo.enabledLayerCount =
        static_cast<uint32_t>(validationLayers.size());
    createInfo.ppEnabledLayerNames = validationLayers.data();
    layers.populateDebugMessengerCreateInfo(debugCreateInfo);
    createInfo.pNext = (VkDebugUtilsMessengerCreateInfoEXT *)&debugCreateInfo;
  } else {
    createInfo.enabledLayerCount = 0;
    createInfo.pNext = nullptr;
  }

  if (vkCreateInstance(&createInfo, nullptr, &ctx.instance) != VK_SUCCESS) {
    throw std::runtime_error("failed to create instance!");
  }
}

Instance::~Instance() { vkDestroyInstance(ctx.instance, nullptr); }
