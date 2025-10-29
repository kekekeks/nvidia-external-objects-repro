This is a repro for an issue with Vulkan->OpenGL interop via <insert info here> with 
shared images starting from approximately 0x200000 in size (e. g. 816x600 of 0x1FE000 bytes is ok 817x600 of 0x208000 bytes is not).

Starting from that size the image contents are blank when accessed by OpenGL.


This reproduces with Linux nvidia drivers starting from at least 550. The last known driver without the issue is 535.
The hardware we've tested with:

- NVIDIA RTX 4000 Ada Generation Mobile
- NVIDIA RTX A4000
- NVIDIA RTX 5070 Ti


Intel and AMD GPUs do not exhibit the issue.