#!/usr/bin/tclsh
#
# Convert Raw Hex Value to Celcius
#

proc ds18b20_hex_to_temp {lsb_hex msb_hex} {

    # Scan hex values into integer variables
    set lsb [scan $lsb_hex %x]
    set msb [scan $msb_hex %x]

    # Combine MSB and LSB into an unsigned 16-bit integer
    set raw [expr {($msb << 8) | $lsb}]

    # Convert from 16-bit two's complement to signed integer if negative
    if {$raw & 0x8000} {
        set raw [expr {$raw - 0x10000}]
    }

    # Multiply by 0.0625°C (12-bit default resolution)
    set temp_c [expr {$raw * 0.0625}]

    return $temp_c
}

# --- Test Values ---
puts [format "Test: 85.0°C: %.4f °C" [ds18b20_hex_to_temp "50" "05"]]
puts [format "Test: 25.0625°C: %.4f °C" [ds18b20_hex_to_temp "0x91" "0x01"]]
puts [format "Test: -10.125°C: %.4f °C" [ds18b20_hex_to_temp "5E" "FF"]]
puts [format "Test: -55.0°C: %.4f °C" [ds18b20_hex_to_temp "90" "FC"]]

# -- Steve's Output
puts [format "Steve: %.4f °C" [ds18b20_hex_to_temp "64" "01"]]
