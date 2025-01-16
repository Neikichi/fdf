#!/bin/bash

# Directory containing test maps
MAP_DIR="./test_maps"

# Check if the directory exists
if [ ! -d "$MAP_DIR" ]; then
    echo "Error: Directory $MAP_DIR does not exist."
    exit 1
fi

# Create an indexed list of maps
maps=("$MAP_DIR"/*.fdf)

# Show the list of maps with their indices
echo "Available Maps:"
for i in "${!maps[@]}"; do
    echo "[$i] ${maps[$i]}"
done

# Prompt the user for an index
echo "Enter the index of the map you want to test:"
read -r index

# Validate the index
if ! [[ "$index" =~ ^[0-9]+$ ]] || [ "$index" -lt 0 ] || [ "$index" -ge "${#maps[@]}" ]; then
    echo "Invalid index. Please enter a number between 0 and $((${#maps[@]} - 1))."
    exit 1
fi

# Run the selected map
selected_map="${maps[$index]}"
echo "Running ./fdf with $selected_map"
./fdf "$selected_map"
