# SPDX-License-Identifier: GPL-2.0-only

dtb-$(CONFIG_ARCH_LAHAINA) += \
	lahaina.dtb \
	lahaina-v2.dtb \
	lahaina-v2.1.dtb \
	lahainap.dtb \
	lahainap-v2.dtb \
	lahainap-v2.1.dtb

ifeq ($(CONFIG_BUILD_ARM64_DT_OVERLAY),y)
dtbo-$(CONFIG_ARCH_JUDAU) += \
	lahaina-judau-overlay.dtbo

lahaina-judau-overlay.dtbo-base := \
	lahaina.dtb \
	lahaina-v2.dtb \
	lahaina-v2.1.dtb \
	lahainap.dtb \
	lahainap-v2.dtb \
	lahainap-v2.1.dtb
endif

always		:= $(dtb-y)
subdir-y	:= $(dts-dirs)
clean-files	:= *.dtb *.dtbo
