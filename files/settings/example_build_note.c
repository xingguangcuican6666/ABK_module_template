// SPDX-License-Identifier: GPL-2.0
#include <linux/abk_plugin.h>
#include <linux/errno.h>
#include <linux/init.h>
#include <linux/printk.h>
#include <linux/string.h>

/* Only the serialized settings callbacks below touch this state. */
static int enabled, mode, messages;
static int every = 1, limit = 10;
static unsigned int changes;

static int *lookup_key(const char *key)
{
	if (!strcmp(key, "enabled"))
		return &enabled;
	if (!strcmp(key, "mode"))
		return &mode;
	if (!strcmp(key, "every"))
		return &every;
	if (!strcmp(key, "limit"))
		return &limit;
	return NULL;
}

static int get_setting(const char *key, int *value)
{
	int *field = lookup_key(key);

	if (field)
		*value = *field;
	else if (!strcmp(key, "messages"))
		*value = messages;
	else
		return -ENOENT;
	return 0;
}

static int set_setting(const char *key, int value)
{
	int *field = lookup_key(key);

	if (!field || (field == &every && value < 1))
		return -EINVAL;
	if (*field == value)
		return 0;
	*field = value;
	if (enabled && messages < limit && ++changes % every == 0) {
		if (mode)
			pr_info("example_build_note: %s=%d\n", key, value);
		else
			pr_info("example_build_note: %s changed\n", key);
		messages++;
	}
	return 0;
}

static const struct abk_plugin_ops settings = {
	.id = "example_build_note",
	.get_setting = get_setting,
	.set_setting = set_setting,
};

static int __init example_build_note_init(void)
{
	return abk_plugin_register(&settings);
}
late_initcall(example_build_note_init);
