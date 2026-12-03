

def person_lister(f):
    def inner(people):
        people_sorted = sorted(people, key=lambda person: int(person[2]))
        result = []
        for person in people_sorted:
            result.append(f(person))
        return result
    return inner

