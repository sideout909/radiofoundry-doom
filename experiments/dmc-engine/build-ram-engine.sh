#!/usr/bin/env bash
# Compile the compact engine components; this is not a final firmware link.
set -eu
: "${DMC_SOURCE:?Set DMC_SOURCE to the pinned DMC100-Doom checkout}"
: "${DMC_GEN:?Set DMC_GEN to converter-generated headers and tables}"
: "${CSKY_PREFIX:?Set CSKY_PREFIX to the C-SKY toolchain prefix}"
case "${DP10_LINK_MODE:-ram}" in
 ram) link_name=ram-engine; build_name=build-ram; startup_flags=() ;;
 hybrid) link_name=ram-engine; build_name=build-hybrid-ram; startup_flags=(-DDP10_XIP) ;;
 xip) link_name=xip-engine; build_name=build-xip; startup_flags=(-DDP10_XIP) ;;
 *) echo 'DP10_LINK_MODE must be ram, hybrid or xip' >&2; exit 1 ;;
esac
save_flags=()
if [ "${DP10_ENABLE_SAVE:-0}" = 1 ]; then save_flags=(-DDP10_ENABLE_SAVE -DDMC_HASHORDER); fi
out=$(mktemp -d)
trap 'rm -r "$out"' EXIT
includes=(-I"$DMC_SOURCE/engine/stub/include" -I"$DMC_SOURCE/engine" -I"$DMC_SOURCE/port/data" -I"$DMC_SOURCE/port/render" -I"$DMC_SOURCE/port/obj" -I"$DMC_SOURCE/port/math" -I"$DMC_SOURCE/platform" -I"$DMC_SOURCE/port/game" -I"$DMC_SOURCE/port/ovl" -I"$DMC_GEN")
files=("$DMC_SOURCE"/engine/*.c "$DMC_SOURCE"/port/data/*.c "$DMC_SOURCE"/port/render/*.c "$DMC_SOURCE"/port/obj/*.c "$DMC_SOURCE/port/math/trig.c" "$DMC_GEN/info.c" "$DMC_GEN/colormap.c" "$DMC_GEN/trig_tables.c" "$DMC_GEN/view.c")
i=0
for src in "${files[@]}"; do
 case "${src##*/}" in w_wad.c|w_file.c|z_zone.c|am_map.c) continue;; esac
 extra=()
 if [ "${src##*/}" = r_band.c ]; then extra=(-DR_BandCompose=dp10_original_band_compose); fi
 "$CSKY_PREFIX-gcc" -mcpu=ck803s -mlittle-endian -mno-high-registers -msoft-float -fwrapv -fsigned-char -std=gnu11 -Os -DDMC_FW "${save_flags[@]}" -ffunction-sections -fdata-sections -ffreestanding -fno-common "${extra[@]}" "${includes[@]}" -c "$src" -o "$out/$i.o"
 i=$((i+1))
done
"$CSKY_PREFIX-ld" -r "$out"/*.o -o "$out/combined.o"
printf 'Compiled %s translation units; relocatable object sections:\n' "$i"
"$CSKY_PREFIX-size" "$out/combined.o"
printf 'Unresolved references (platform, frontend and runtime still needed):\n'
"$CSKY_PREFIX-nm" -u "$out/combined.o"

script_dir=$(cd "$(dirname "$0")" && pwd)
workspace=$(cd "$script_dir/../../../.." && pwd)
# Partial DP10 integration: weaken placeholder symbols so real adapters override them.
# The entry, front end, allocator, framebuffer layout and several services remain stubs.
project=$(cd "$script_dir/../.." && pwd)
for part in input_dp10 input_engine i_dp10 time_dp10 nor_dp10 spi_read q128_save display_pump display_st7735 menu_compose_dp10 menu_idle_dp10 zone_dp10 level_cache cache_layout board_dp10 errors_dp10 video_dp10 runtime_dp10 memory_dp10 speaker_dp10 sound_synth sound_engine volume_dp10 battery_dp10; do
 "$CSKY_PREFIX-gcc" -mcpu=ck803s -mlittle-endian -mno-high-registers -msoft-float -fwrapv -fsigned-char -std=gnu11 -Os -DDMC_FW "${save_flags[@]}" -ffunction-sections -fdata-sections -ffreestanding -fno-builtin -fno-common "${includes[@]}" -I"$project/drivers/display/st7735" -c "$project/port/dp10/$part.c" -o "$out/real_$part.o"
done
if [ "${DP10_ENABLE_SAVE:-0}" = 1 ]; then
 "$CSKY_PREFIX-gcc" -mcpu=ck803s -mlittle-endian -mno-high-registers -msoft-float -fwrapv -fsigned-char -std=gnu11 -Os -DDMC_FW "${save_flags[@]}" -ffunction-sections -fdata-sections -ffreestanding -fno-common "${includes[@]}" -c "$DMC_SOURCE/port/game/g_save.c" -o "$out/real_g_save.o"
fi
# Native overlay tables for frontend size investigation only (not hardware firmware).
for part in fe_glue l_menu l_wi l_finale l_save; do
 "$CSKY_PREFIX-gcc" -mcpu=ck803s -mlittle-endian -mno-high-registers -msoft-float -fwrapv -fsigned-char -std=gnu11 -Os -DDMC_FW "${save_flags[@]}" -ffunction-sections -fdata-sections -ffreestanding -fno-common -DPLAT_HOST "${includes[@]}" -c "$DMC_SOURCE/port/game/$part.c" -o "$out/front_$part.o"
done
"$CSKY_PREFIX-gcc" -mcpu=ck803s -mlittle-endian -mno-high-registers -msoft-float -fwrapv -fsigned-char -std=gnu11 -Os -DDMC_FW "${save_flags[@]}" -ffunction-sections -fdata-sections -ffreestanding -fno-common "${includes[@]}" -c "$project/port/dp10/resident_overlay.c" -o "$out/front_resident_overlay.o"

for src in "$DMC_SOURCE/port/game/libc_dmc.c" "$DMC_SOURCE/platform/text.c"; do
 part=$(basename "$src" .c)
 "$CSKY_PREFIX-gcc" -mcpu=ck803s -mlittle-endian -mno-high-registers -msoft-float -fwrapv -fsigned-char -std=gnu11 -Os -DDMC_FW "${save_flags[@]}" -ffunction-sections -fdata-sections -ffreestanding -fno-common "${extra[@]}" "${includes[@]}" -c "$src" -o "$out/real_upstream_$part.o"
done
# Retain the upstream PC-speaker sequencer, but supply DP10's I_* sound hooks.
"$CSKY_PREFIX-gcc" -mcpu=ck803s -mlittle-endian -mno-high-registers -msoft-float -fwrapv -fsigned-char -std=gnu11 -Os -DDMC_FW "${save_flags[@]}" -ffunction-sections -fdata-sections -ffreestanding -fno-common "${includes[@]}" -DI_InitSound=pcs_unused_init -DI_UpdateSound=pcs_unused_update -DI_GetSfxLumpNum=pcs_unused_lump -DI_StartSound=pcs_unused_start -DI_StopSound=pcs_unused_stop -DI_SoundIsPlaying=pcs_unused_playing -DI_UpdateSoundParams=pcs_unused_params -c "$DMC_SOURCE/port/game/s_pcspk.c" -o "$out/real_pcspk.o"
ref="$workspace/references/radiofoundry"
"$CSKY_PREFIX-gcc" -mcpu=ck803s -mlittle-endian -mno-high-registers -msoft-float -Os -DDMC_FW "${save_flags[@]}" -ffunction-sections -fdata-sections -ffreestanding -DHRC_XIP_DIVIDER=4 "${startup_flags[@]}" -I"$ref/hal" -I"$ref/platform/hrc7000" "${includes[@]}" -I"$project/port/dp10" -c "$project/port/dp10/startup_dp10.c" -o "$out/startup.o"
"$CSKY_PREFIX-gcc" -mcpu=ck803s -mlittle-endian -mno-high-registers -msoft-float -Os -ffunction-sections -fdata-sections -ffreestanding -DHRC_XIP_DIVIDER=4 -I"$ref/hal" -I"$ref/platform/hrc7000" -c "$workspace/port/dp10_xip_option/clock.c" -o "$out/clock.o"
"$CSKY_PREFIX-gcc" -mcpu=ck803s -mlittle-endian -mno-high-registers -msoft-float -c "$project/port/dp10/start.S" -o "$out/start.o"
"$CSKY_PREFIX-gcc" -mcpu=ck803s -mlittle-endian -mno-high-registers -msoft-float -Os -ffunction-sections -fdata-sections -ffreestanding -I"$project/drivers/display/st7735" -c "$project/drivers/display/st7735/st7735.c" -o "$out/display.o"
"$CSKY_PREFIX-gcc" -mcpu=ck803s -mlittle-endian -mno-high-registers -msoft-float -nostdlib -nostartfiles -Wl,--gc-sections,--undefined=dp10_spi_init,--undefined=dp10_spi_read,--undefined=dp10_nor_configure,--undefined=dp10_pump_configure,--undefined=dp10_st7735_row,--undefined=ovl_tab_MENU,--undefined=ovl_tab_WI,--undefined=ovl_tab_FINALE,--undefined=ovl_tab_SAVEG,--undefined=ovl_cnt_MENU,--undefined=ovl_cnt_WI,--undefined=ovl_cnt_FINALE,--undefined=ovl_cnt_SAVEG,-Map,"$out/frontend.map" -T "$script_dir/$link_name.ld" "$out/start.o" "$out/startup.o" "$out/clock.o" "$out/display.o" "$out/combined.o" "$out"/real_*.o "$out"/front_*.o -lgcc -o "$out/frontend.elf"
printf 'ENGINE EXPERIMENT (%s):\n' "$link_name"
"$CSKY_PREFIX-size" "$out/frontend.elf"
"$CSKY_PREFIX-nm" "$out/frontend.elf" | awk '$2 == "W" || $2 == "V" {print}'
printf 'This %s build remains unvalidated on hardware.\n' "$link_name"

mkdir -p "$script_dir/$build_name"
cp "$out/frontend.elf" "$script_dir/$build_name/engine.elf"
cp "$out/frontend.map" "$script_dir/$build_name/engine.map"
"$CSKY_PREFIX-objcopy" -O binary "$out/frontend.elf" "$script_dir/$build_name/engine.bin"
"$CSKY_PREFIX-size" "$out/frontend.elf"
sha256sum "$script_dir/$build_name/engine.bin"
