def skip_animals(animals, skip)
    result = []
    
    animals.each_with_index do |animal, index|
      if index >= skip
        result << "#{index}:#{animal}"
      end
    end
    
    result
  end
