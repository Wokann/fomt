MID_ASM_DIR := $(MID_SUBDIR)
MID_CONFIG := $(MID_SUBDIR)/midi.cfg
ALL_MID_ASM := $(patsubst %.mid,%.s,$(wildcard $(MID_SUBDIR)/*.mid))
DIRECT_SOUND_DIR := sound/direct_sound_samples
DIRECT_SOUND_BINS := $(patsubst %.wav,%.bin,$(wildcard $(DIRECT_SOUND_DIR)/*.wav))

$(MID_BUILDDIR)/%.o: $(MID_ASM_DIR)/%.s $(MID_BUILDDIR)/%.d
	@echo "AS $<"
	@$(AS) $(ASFLAGS) -I sound -o $@ $<

sound/%.bin: sound/%.wav $(WAV2AGB)
	@$(WAV2AGB) -b $< $@

# MIDI config lines hold the source filename and its normal mid2agb options.
# Omitting -R keeps the current reverb in game. Use -R0 to reset it to zero.
define MIDI_RULE
$(MID_ASM_DIR)/$(basename $(patsubst %:,%,$(word 1,$1))).s: $(MID_SUBDIR)/$(patsubst %:,%,$(word 1,$1)) $(MID_CONFIG) $(MID2AGB)
	@$$(MID2AGB) $$< $$@ $(wordlist 2,999,$1)
endef

$(foreach line,$(shell sed 's/ /__SPACE__/g' $(MID_CONFIG)),$(eval $(call MIDI_RULE,$(subst __SPACE__, ,$(line)))))
