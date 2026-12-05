

def get_attr_number(node):
    total = len(node.attrib)
    for child in node:
        total += get_attr_number(child)
    return total

