#include <vulkan/vulkan.h>
#include <memory>

#ifndef REPRO_VULCANCONTENT_H
#define REPRO_VULCANCONTENT_H


class VulkanContext {
public:
    VkInstance instance;
    VkPhysicalDevice physicalDevice;
    VkDevice device;
    VkQueue queue;
    uint32_t queueFamilyIndex;
    VulkanContext();
    ~VulkanContext();
};

/*_imageUsageFlags =
                ImageUsageFlags.ColorAttachmentBit | ImageUsageFlags.TransferDstBit |
                ImageUsageFlags.TransferSrcBit | ImageUsageFlags.SampledBit;

            //MipLevels = MipLevels != 0 ? MipLevels : (uint)Math.Floor(Math.Log(Math.Max(Size.Width, Size.Height), 2));

            var handleType = RuntimeInformation.IsOSPlatform(OSPlatform.Windows) ?
                (supportedHandleTypes.Contains(KnownPlatformGraphicsExternalImageHandleTypes.D3D11TextureNtHandle)
                 && !supportedHandleTypes.Contains(KnownPlatformGraphicsExternalImageHandleTypes.VulkanOpaqueNtHandle) ?
                    ExternalMemoryHandleTypeFlags.D3D11TextureBit :
                    ExternalMemoryHandleTypeFlags.OpaqueWin32Bit) :
                ExternalMemoryHandleTypeFlags.OpaqueFDBit;

            var externalMemoryCreateInfo = new ExternalMemoryImageCreateInfo
            {
                SType = StructureType.ExternalMemoryImageCreateInfo,
                HandleTypes = handleType
            };


            var ioSurfaceCreateInfo = new ExportMetalObjectCreateInfoEXT
            {
                SType = StructureType.ExportMetalObjectCreateInfoExt,
                ExportObjectType = ExportMetalObjectTypeFlagsEXT.IosurfaceBitExt
            };

            _hasIOSurface = exportable && RuntimeInformation.IsOSPlatform(OSPlatform.OSX);

            var imageCreateInfo = new ImageCreateInfo
            {
                PNext = exportable ?
                    RuntimeInformation.IsOSPlatform(OSPlatform.OSX) ?
                        &ioSurfaceCreateInfo :
                        &externalMemoryCreateInfo : null,
                SType = StructureType.ImageCreateInfo,
                ImageType = ImageType.Type2D,
                Format = Format,
                Extent =
                    new Extent3D((uint?)Size.Width,
                        (uint?)Size.Height, 1),
                MipLevels = MipLevels,
                ArrayLayers = 1,
                Samples = SampleCountFlags.Count1Bit,
                Tiling = Tiling,
                Usage = _imageUsageFlags,
                SharingMode = SharingMode.Exclusive,
                InitialLayout = ImageLayout.Undefined,
                Flags = ImageCreateFlags.CreateMutableFormatBit
            };

            Api
                .CreateImage(_device, imageCreateInfo, null, out var image).ThrowOnError();
            InternalHandle = image;

            if (!exportable || !RuntimeInformation.IsOSPlatform(OSPlatform.OSX))
            {

                Api.GetImageMemoryRequirements(_device, InternalHandle,
                    out var memoryRequirements);

                var dedicatedAllocation = new MemoryDedicatedAllocateInfoKHR
                {
                    SType = StructureType.MemoryDedicatedAllocateInfoKhr, Image = image
                };

                var fdExport = new ExportMemoryAllocateInfo
                {
                    HandleTypes = handleType,
                    SType = StructureType.ExportMemoryAllocateInfo,
                    PNext = &dedicatedAllocation
                };


                var memoryAllocateInfo = new MemoryAllocateInfo
                {
                    PNext =
                        exportable ? handleImport.Handle != IntPtr.Zero ? &handleImport : &fdExport : null,
                    SType = StructureType.MemoryAllocateInfo,
                    AllocationSize = memoryRequirements.Size,
                    MemoryTypeIndex = (uint)VulkanMemoryHelper.FindSuitableMemoryTypeIndex(
                        Api,
                        _physicalDevice,
                        memoryRequirements.MemoryTypeBits, MemoryPropertyFlags.DeviceLocalBit)
                };

                Api.AllocateMemory(_device, memoryAllocateInfo, null,
                    out var imageMemory).ThrowOnError();

                _imageMemory = imageMemory;


                MemorySize = memoryRequirements.Size;

                Api.BindImageMemory(_device, InternalHandle, _imageMemory, 0).ThrowOnError();
            }

            var componentMapping = new ComponentMapping(
                ComponentSwizzle.Identity,
                ComponentSwizzle.Identity,
                ComponentSwizzle.Identity,
                ComponentSwizzle.Identity);

            AspectFlags = ImageAspectFlags.ColorBit;

            var subresourceRange = new ImageSubresourceRange(AspectFlags, 0, MipLevels, 0, 1);

            var imageViewCreateInfo = new ImageViewCreateInfo
            {
                SType = StructureType.ImageViewCreateInfo,
                Image = InternalHandle,
                ViewType = ImageViewType.Type2D,
                Format = Format,
                Components = componentMapping,
                SubresourceRange = subresourceRange
            };

            Api
                .CreateImageView(_device, imageViewCreateInfo, null, out var imageView)
                .ThrowOnError();

            _imageView = imageView;

            _currentLayout = ImageLayout.Undefined;

            TransitionLayout(ImageLayout.ColorAttachmentOptimal, AccessFlags.NoneKhr, false);*/

class VulkanExportableImage{
    std::shared_ptr<VulkanContext> context;
    VkDeviceMemory memory;
public:
    VkImage image;
    int width, height;
    size_t memorySize;
    int exportFd();
    VulkanExportableImage(std::shared_ptr<VulkanContext> context, int width, int height);
    ~VulkanExportableImage();
};

class VulkanExportableSemaphore{
     std::shared_ptr<VulkanContext> context;
public:
    VkSemaphore semaphore;
    int exportFd();
    VulkanExportableSemaphore(std::shared_ptr<VulkanContext> context);
    ~VulkanExportableSemaphore();
};

void ClearAndPrepareForExport(
    std::shared_ptr<VulkanContext> context,
    VulkanExportableImage* image,
    VulkanExportableSemaphore* semaphore,
    float r, float g, float b, float a);

#endif //REPRO_VULCANCONTENT_H
