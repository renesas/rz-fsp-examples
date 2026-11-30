echo "Post build script started"

project_dir=$(cd "$(dirname "$0")/.." && pwd)

if [ -n "$1" ]; then
  inputfilename=$1
elif [ -n "$BuildArtifactFileName" ]; then
  inputfilename=$BuildArtifactFileName
elif [ -n "$BUILDARTIFACTFILENAME" ]; then
  inputfilename=$BUILDARTIFACTFILENAME
fi

if [ -n "$2" ]; then
  objcopy=$2
else
  objcopy=arm-none-eabi-objcopy
fi

filebody=${inputfilename%.*}

if [ -d "${project_dir}/rz/fsp/src/bsp/mcu/all/cm" ]; then
  "${objcopy}" -O binary -R .resource_table "${filebody}.elf" "${filebody}.bin"
  "${objcopy}" -I binary -O srec --adjust-vma 0x60000000 --srec-forceS3 "${filebody}.bin" "${filebody}.srec"
else
  "${objcopy}" -O binary -j .header -j .header_reserved "${inputfilename}" "${filebody}_header.bin"
  "${objcopy}" -O binary -j .itcm_load_section0 -j .itcm_load_section1 "${inputfilename}" "${filebody}_itcm.bin"
  "${objcopy}" -O binary -j .sram_load_section0 -j .sram_load_section1 "${inputfilename}" "${filebody}_sram.bin"
  "${objcopy}" -O binary -j .sdram_load_section "${inputfilename}" "${filebody}_sdram.bin"

  cat "${filebody}_header.bin" "${filebody}_itcm.bin" "${filebody}_sram.bin" "${filebody}_sdram" > "${filebody}.bin" 2> /dev/null || true

  header_file="${project_dir}\rz_cfg\fsp_cfg\bsp\bsp_mcu_family_cfg.h"
  core_definition=$(grep "BSP_CR8_CORE_NUM" "$header_file")
  core_num=$(echo "$core_definition" | cut -d ' ' -f 3)

  if [ "$core_num" = "0" ] || [ "$core_num" = "(0)" ]; then
    "${objcopy}" -I binary -O srec --adjust-vma 0x60200000 --srec-forceS3 "${filebody}.bin" "${filebody}.srec"
  else
    "${objcopy}" -I binary -O srec --adjust-vma 0x61300000 --srec-forceS3 "${filebody}.bin" "${filebody}.srec"
  fi
fi

echo "Post build script complete"
