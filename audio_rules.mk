MID2AGB := tools/mid2agb/mid2agb$(EXE)
WAV2AGB := tools/wav2agb/wav2agb$(EXE)
MIDI_DIR := sound/songs/midi
MIDI_CONFIG := $(MIDI_DIR)/midi.cfg
MIDI_INCLUDES := $(patsubst %.mid,%.inc,$(wildcard $(MIDI_DIR)/*.mid))
DIRECT_SOUND_DIR := sound/direct_sound_samples
DIRECT_SOUND_BINS := $(patsubst %.wav,%.bin,$(wildcard $(DIRECT_SOUND_DIR)/*.wav))

$(MID2AGB): $(wildcard tools/mid2agb/*.cpp tools/mid2agb/*.h) tools/mid2agb/Makefile
	@$(MAKE) -C tools/mid2agb $(notdir $@)

$(WAV2AGB): $(wildcard tools/wav2agb/*.cpp tools/wav2agb/*.h) tools/wav2agb/Makefile
	@$(MAKE) -C tools/wav2agb $(notdir $@)

$(DIRECT_SOUND_DIR)/%.bin: $(DIRECT_SOUND_DIR)/%.wav $(WAV2AGB)
	@$(WAV2AGB) -b $< $@

# MIDI config lines hold the source filename and its normal mid2agb options.
define MIDI_RULE
$(MIDI_DIR)/$(basename $(patsubst %:,%,$(word 1,$1))).inc: $(MIDI_DIR)/$(patsubst %:,%,$(word 1,$1)) $(MIDI_CONFIG) $(MID2AGB)
	@$$(MID2AGB) $$< $$@ $(wordlist 2,999,$1)
endef

$(foreach line,$(shell sed 's/ /__SPACE__/g' $(MIDI_CONFIG)),$(eval $(call MIDI_RULE,$(subst __SPACE__, ,$(line)))))

$(BUILD_DIR)/sound/sound_data.d: audio_rules.mk | $(MIDI_INCLUDES)
