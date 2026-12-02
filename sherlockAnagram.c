int sherlockAndAnagrams(char* s) {
     int n = strlen(s);
    int count = 0;

    for (int i = 0; i < n; i++) {
        int freq1[26] = {0};

        for (int j = i; j < n; j++) {
            freq1[s[j] - 'a']++;

            int freq2[26] = {0};

            for (int k = i + 1; k < n; k++) {
                int freq2[26] = {0};

                for (int l = k; l < n; l++) {
                    freq2[s[l] - 'a']++;

                    int same = 1;

                    for (int x = 0; x < 26; x++) {
                        if (freq1[x] != freq2[x]) {
                            same = 0;
                            break;
                        }
                    }

                    if (same) {
                        count++;
                    }
                }
            }
        }
    }

    return count;

}