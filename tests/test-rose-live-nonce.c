#include <assert.h>
#include <stdint.h>

#include <libtatsu/tss.h>
#include <plist/plist.h>

static void check_live_nonce(int present, uint8_t value)
{
	plist_t parameters = plist_new_dict();
	plist_t request = plist_new_dict();
	plist_t copied;

	plist_dict_set_item(parameters, "Manifest", plist_new_dict());
	if (present) {
		plist_dict_set_item(parameters, "Rap,SocLiveNonce", plist_new_bool(value));
	}

	assert(tss_request_add_rose_tags(request, parameters, NULL) == 0);
	copied = plist_dict_get_item(request, "Rap,SocLiveNonce");
	if (present) {
		uint8_t actual = !value;
		assert(copied != NULL);
		assert(plist_get_node_type(copied) == PLIST_BOOLEAN);
		plist_get_bool_val(copied, &actual);
		assert(actual == value);
	} else {
		assert(copied == NULL);
	}

	plist_free(request);
	plist_free(parameters);
}

int main(void)
{
	check_live_nonce(0, 0);
	check_live_nonce(1, 0);
	check_live_nonce(1, 1);
	return 0;
}
