from pathlib import Path
from PIL import Image
import os

DATA_FOLDER = Path("data")
VALID_EXTENSIONS = {".png"}
PAD_TO_MULTIPLE_OF_4 = True


def next_multiple_of_4(value):
    return value if value % 4 == 0 else value + (4 - value % 4)


def fix_png(path):
    try:
        image = Image.open(path)
        old_mode = image.mode
        old_size = image.size
        image = image.convert("RGBA")

        if PAD_TO_MULTIPLE_OF_4 == True:
            old_width, old_height = image.size
            new_width = next_multiple_of_4(old_width)
            new_height = next_multiple_of_4(old_height)

            if (new_width, new_height) != image.size:
                padded_image = Image.new("RGBA", (new_width, new_height), (0, 0, 0, 0))
                padded_image.paste(image, (0, 0))
                image = padded_image
        image.save(path, format="PNG")

        print(f"Fixed: {path}")
        print(f"  before: {old_mode}, {old_size}")
        print(f"  after : RGBA, {image.size}")
        print()

    except Exception as error:
        print(f"FAILED: {path}")
        print(f"  {error}")
        print()


def fix_all_images():
    if not DATA_FOLDER.exists():
        print("Could not find the data folder.")
        print("Make sure this script is inside your ITERATION1 project folder.")
        return

    image_paths = []

    for path in DATA_FOLDER.rglob("*"):
        if path.is_file() and path.suffix.lower() in VALID_EXTENSIONS:
            image_paths.append(path)

    if not image_paths:
        print("No PNG images found inside data/.")
        return

    print(f"Found {len(image_paths)} PNG image(s).\n")

    for path in image_paths:
        fix_png(path)

    print("Done. All PNG images in data/ have been converted to RGBA.")
    print("Now rebuild with: rm -rf build boot.dol boot.elf boot.map && make")
    print()


def main():
    print("WiiAudioPlayer image fixer")
    print("--------------------------")
    print("Press ENTER to convert every PNG in data/ to RGBA.")
    print("Type q then ENTER to quit.")
    print()

    while True:
        user_input = input("Press ENTER to fix images, or q to quit: ")

        if user_input.lower().strip() == "q":
            print("Exiting.")
            break

        fix_all_images()


if __name__ == "__main__":
    main()