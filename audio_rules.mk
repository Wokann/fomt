MID2AGB := tools/mid2agb/mid2agb$(EXE)
WAV2AGB := tools/wav2agb/wav2agb$(EXE)
MID_ASM_DIR := $(MID_SUBDIR)
MID_CONFIG := $(MID_SUBDIR)/midi.cfg
MID_ASM := $(patsubst %.mid,%.s,$(MID_SRCS))
DIRECT_SOUND_DIR := sound/direct_sound_samples
DIRECT_SOUND_BINS := $(patsubst %.wav,%.bin,$(wildcard $(DIRECT_SOUND_DIR)/*.wav))

$(MID2AGB): $(wildcard tools/mid2agb/*.cpp tools/mid2agb/*.h) tools/mid2agb/Makefile
	@$(MAKE) -C tools/mid2agb $(notdir $@)

$(WAV2AGB): $(wildcard tools/wav2agb/*.cpp tools/wav2agb/*.h) tools/wav2agb/Makefile
	@$(MAKE) -C tools/wav2agb $(notdir $@)

$(SONG_BUILDDIR)/%.o: $(SONG_SUBDIR)/%.s $(SONG_BUILDDIR)/%.d
	@echo "AS $<"
	@$(AS) $(ASFLAGS) -I sound -o $@ $<

$(MID_BUILDDIR)/%.o: $(MID_ASM_DIR)/%.s $(MID_BUILDDIR)/%.d
	@echo "AS $<"
	@$(AS) $(ASFLAGS) -I sound -o $@ $<

sound/%.bin: sound/%.wav $(WAV2AGB)
	@$(WAV2AGB) -b $< $@

# MIDI config lines hold the source filename and its normal mid2agb options.
define MIDI_RULE
$(MID_ASM_DIR)/$(basename $(patsubst %:,%,$(word 1,$1))).s: $(MID_SUBDIR)/$(patsubst %:,%,$(word 1,$1)) $(MID_CONFIG) $(MID2AGB)
	@$$(MID2AGB) $$< $$@ $(wordlist 2,999,$1)
endef

$(foreach line,$(shell sed 's/ /__SPACE__/g' $(MID_CONFIG)),$(eval $(call MIDI_RULE,$(subst __SPACE__, ,$(line)))))
