def minion_game(string):
    vowels = 'AEIOU'
    
    kevin_score = 0
    stuart_score = 0
    length = len(string)
    
    # Iterate through each character in the string
    for i in range(length):
        if string[i] in vowels:
            # Kevin gets points for vowels
            kevin_score += (length - i)
        else:
            # Stuart gets points for consonants
            stuart_score += (length - i)
            
    # Determine the winner
    if kevin_score > stuart_score:
        print(f"Kevin {kevin_score}")
    elif stuart_score > kevin_score:
        print(f"Stuart {stuart_score}")
    else:
        print("Draw")

