#include "dsp.h"
#include "params.h"

void
dsp_init_state(plugin_t *self, const clap_host_t *host)
{
	self->host = host;
	/* atomic_init plugin params */
}


void
dsp_handle_event(plugin_t *self, const clap_event_header_t *hdr)
{
	(void) self;
	if (hdr->space_id != CLAP_CORE_EVENT_SPACE_ID)
		return;

	if (hdr->type == CLAP_EVENT_PARAM_VALUE) {
		const clap_event_param_value_t *ev = (const clap_event_param_value_t *) hdr;
		/* check param and atomic_store_explicit */
		(void) ev;
	}
}


clap_process_status
dsp_process(const clap_plugin_t *p, const clap_process_t *proc)
{
	plugin_t *self = (plugin_t *) p->plugin_data;

	uint32_t ev_count = proc->in_events ? proc->in_events->size(proc->in_events) : 0;
	for (uint32_t i = 0; i < ev_count; i++) {
		dsp_handle_event(self, proc->in_events->get(proc->in_events, i));
	}

	if (proc->audio_inputs_count == 0 || proc->audio_outputs_count == 0)
		return CLAP_PROCESS_CONTINUE;

	/* atomic_load_explicit params */
	const clap_audio_buffer_t *in = &proc->audio_inputs[0];
	const clap_audio_buffer_t *out = &proc->audio_outputs[0];
	uint32_t chs = in->channel_count < out->channel_count ? in->channel_count : out->channel_count;

	for (uint32_t c = 0; c < chs; c++) {
		const float *src = in->data32[c];
		float *dst = out->data32[c];
		if (!src || !dst)
			continue;
		for (uint32_t i = 0; i < proc->frames_count; i++) {
			/* process here */
			dst[i] = src[i];
		}
	}

	return CLAP_PROCESS_CONTINUE;
}
