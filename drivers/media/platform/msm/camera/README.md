# Spectra camera driver

The downstream Qualcomm Spectra (CAMSS v170) camera stack, ported to mainline.
It provides the request-manager, sync, sensor, ISP (IFE) and ICP ABI that openpilot's camerad
uses. Mainline CAMSS can only capture RAW, so this driver stays until mainline
has an ISP.

Only the objects listed in `Kbuild` are built, which leaves out every block
openpilot's camerad never opens.

- `spectra_module.c` registers the components in dependency order.
- The headers for userspace are in `include/uapi/media`.
- The device tree nodes are in
  `arch/arm64/boot/dts/qcom/sdm845-comma-spectra.dtsi`.
- The ICP loads `CAMERA_ICP.elf` through the firmware loader.
