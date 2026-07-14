function return_array = get_range_str(first,last)
    return_array = [];
    
    for i = first:last
        return_array = [return_array string(sprintf('%.02d',i))];
    end
end

