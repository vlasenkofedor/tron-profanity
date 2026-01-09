#include "Mode.hpp"
#include <stdexcept>

#include <iostream>
#include <sstream>
#include <vector>
#include <fstream>
#include <string>

Mode::Mode() : score(0), prefixCount(0), suffixCount(0), matchingCount(0) {

}

static std::string::size_type hexValueNoException(char c) {
	const std::string hex = "0123456789abcdef";
	const std::string::size_type ret = hex.find(tolower(c));
	return ret;
}

Mode Mode::matching(std::string matchingInput) {
	Mode r;
	std::vector<std::string> matchingList;

	if(matchingInput.size() == 34 && matchingInput[0] == 'T') {
		std::stringstream ss;
		matchingInput.erase(10, 14);
		for (const char &item: matchingInput) {
			ss << std::hex << int(item);
		}
		matchingList.push_back(ss.str());
	} else {
		std::ifstream file(matchingInput);
		if (file.is_open()) {
			std::string line;
			while (std::getline(file, line)) {
				std::stringstream ss;
				if(line.size() == 20 || line.size() == 34) {
					if(line.size() == 34) {
						line.erase(10, 14);
					}
					for (const char &item: line) {
						ss << std::hex << int(item);
					}
					matchingList.push_back(ss.str());
				}
			}
		} else {
			std::cout << "error: Failed to open matching file. :<" << std::endl;
		}
	}
	
	if(matchingList.size() > 0) {
		r.matchingCount = matchingList.size();
		for( size_t j = 0; j < matchingList.size(); j += 1) {
			const std::string matchingItem = matchingList[j];
			for( size_t i = 0; i < matchingItem.size(); i += 2 ) {
				const size_t indexHi = hexValueNoException(matchingItem[i]);
				const size_t indexLo = (i + 1) < matchingItem.size() ? hexValueNoException(matchingItem[i+1]) : std::string::npos;
				const unsigned long valHi = (indexHi == std::string::npos) ? 0 : indexHi << 4;
				const unsigned long valLo = (indexLo == std::string::npos) ? 0 : indexLo;
				const int maskHi = (indexHi == std::string::npos) ? 0 : 0xF << 4;
				const int maskLo = (indexLo == std::string::npos) ? 0 : 0xF;
				r.data1.push_back(maskHi | maskLo);
				r.data2.push_back(valHi | valLo);
			}
		}
	}

	return r;
}

Mode Mode::suffix(std::string suffixInput, bool caseSensitive) {
  Mode r;
  r.matchingCount = 1;
  // Initialize with zeros (20 bytes = 40 hex chars)
  for (int i = 0; i < 20; i++) {
    r.data1.push_back(0); // mask
    r.data2.push_back(0); // value
  }

  size_t len = suffixInput.length();
  if (len > 10)
    len = 10; // limitation

  // Fill from the end (index 19)
  for (size_t i = 0; i < len; ++i) {
    char c = suffixInput[len - 1 - i];
    // Profanity kernel checks 20 bytes.
    // The last byte (index 19) corresponds to the last 2 chars of the address.
    // However, the kernel logic for suffix matching iterates backwards from
    // index 19. We need to set the mask and value for the bytes corresponding
    // to our suffix characters. Since we are matching raw bytes after base58
    // decoding (which is tricky to map 1:1 to chars), we actually need to rely
    // on the existing kernel logic which seems to handle pre-encoded masks?
    // WAIT. The existing code takes a hex string (from file) and converts it to
    // masks. `ethhash_to_tronhash` -> `base58_encode` -> then match. The GPU
    // kernel does `base58_encode` on the hash. The result is a string
    // (represented as bytes/chars). `data1` and `data2` compare against
    // `matchingHash`. `matchingHash` in the kernel is created from
    // `tron_hash_address`. The kernel loop: `for (uint i = 19; i > 10; --i)`
    // checks suffix. `matchingHash` is filled with: `if(i < 10 || i >= 24)`. So
    // `matchingHash` indices 0-9 are prefix, 10-19 are suffix (mapped from
    // address indices 24-33). Address is 34 chars. 24..33 are the last 10
    // chars.

    // So:
    // Suffix char at index 0 (of suffix string "GasPay" -> 'G') should match
    // address char at index 34 - len + 0 In the kernel `matchingHash` array:
    // Index 19 corresponds to address char 33 (last char).
    // Index 18 corresponds to address char 32.
    // ...

    size_t kernelIndex = 19 - i;

    if (caseSensitive) {
      r.data1[kernelIndex] = 0xFF; // Match exactly
      r.data2[kernelIndex] = c;
    } else {
      // Case insensitive
      if (c >= 'a' && c <= 'z')
        c -= 32; // to upper
      else if (c >= 'A' && c <= 'Z')
        ; // already upper

      if (c >= 'A' && c <= 'Z') {
        r.data1[kernelIndex] =
            0xDF; // Mask 0xDF (11011111) ignores bit 5 (case bit)
        r.data2[kernelIndex] = c;
      } else {
        r.data1[kernelIndex] = 0xFF; // Not a letter, exact match
        r.data2[kernelIndex] = c;
      }
    }
  }
  return r;
}
