// SPDX-License-Identifier: GPL-2.0-only
/*
 * Sharp SMEM common area accessor (ported to Linux 4.19 qcom_smem)
 */
#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/err.h>
#include <linux/moduleparam.h>
#include <linux/soc/qcom/smem.h>
#include <soc/qcom/sh_smem.h>

#define SMEM_ID_VENDOR0 134

static sharp_smem_common_type *p_sharp_smem_common_type;
static unsigned char softupdate_flg;

sharp_smem_common_type *sh_smem_get_common_address(void)
{
	if (p_sharp_smem_common_type == NULL) {
		size_t size = 0;
		void *ptr = qcom_smem_get(QCOM_SMEM_HOST_ANY, SMEM_ID_VENDOR0, &size);
		if (IS_ERR(ptr)) {
			int ret = qcom_smem_alloc(QCOM_SMEM_HOST_ANY, SMEM_ID_VENDOR0,
						  SH_SMEM_COMMON_SIZE);
			if (!ret || ret == -EEXIST)
				ptr = qcom_smem_get(QCOM_SMEM_HOST_ANY, SMEM_ID_VENDOR0, &size);
		}
		if (!IS_ERR_OR_NULL(ptr))
			p_sharp_smem_common_type = (sharp_smem_common_type *)ptr;
	}
	return p_sharp_smem_common_type;
}
EXPORT_SYMBOL(sh_smem_get_common_address);

unsigned char sh_smem_get_softupdate_flg(void)
{
	sharp_smem_common_type *p = sh_smem_get_common_address();
	return p ? p->shusb_softupdate_mode_flag : 0;
}
EXPORT_SYMBOL(sh_smem_get_softupdate_flg);

static int sh_smem_get_softupdate_flg_to_user(char *buffer, const struct kernel_param *kp)
{
	softupdate_flg = sh_smem_get_softupdate_flg();
	return param_get_int(buffer, kp);
}

static const struct kernel_param_ops param_ops_softupdate_flg = {
	.get = sh_smem_get_softupdate_flg_to_user,
};
module_param_cb(softupdate_flg, &param_ops_softupdate_flg, &softupdate_flg, 0644);

unsigned long sh_smem_get_fota_boot_mode(void)
{
	sharp_smem_common_type *p = sh_smem_get_common_address();
	return p ? p->fota_boot_mode : 0;
}
EXPORT_SYMBOL(sh_smem_get_fota_boot_mode);

unsigned char sh_smem_get_pvs_flg(void)
{
	sharp_smem_common_type *p = sh_smem_get_common_address();
	return p ? p->sh_pvs_flg : 0;
}
EXPORT_SYMBOL(sh_smem_get_pvs_flg);
