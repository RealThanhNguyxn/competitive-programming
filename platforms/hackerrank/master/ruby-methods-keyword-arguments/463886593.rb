def convert_temp(temperature, input_scale:, output_scale: 'celsius')
    # Step 1: Convert the input temperature to a base scale (Celsius)
    celsius_temp = case input_scale.downcase
                   when 'fahrenheit'
                       (temperature - 32.0) * 5.0 / 9.0
                   when 'kelvin'
                       temperature - 273.15
                   else
                       temperature
                   end

    # Step 2: Convert the base Celsius temperature to the requested output scale
    case output_scale.downcase
    when 'fahrenheit'
        (celsius_temp * 9.0 / 5.0) + 32.0
    when 'kelvin'
        celsius_temp + 273.15
    else
        celsius_temp
    end
end
