class Node:
    def __init__(self, key=0, val=0):
        self.key = key
        self.val = val
        self.prev = None
        self.next = None

class LRUCache:
    def __init__(self, capacity: int):
        self.capacity = capacity
        self.cache = {}  # Map key to the actual Node
        
        # Dummy head and tail to make insertions and deletions easier
        self.head = Node()
        self.tail = Node()
        self.head.next = self.tail
        self.tail.prev = self.head

    def _remove(self, node):
        """Helper to remove a node from the doubly linked list."""
        prev_node = node.prev
        next_node = node.next
        
        prev_node.next = next_node
        next_node.prev = prev_node

    def _add_to_head(self, node):
        """Helper to add a node right after the dummy head (Most Recently Used)."""
        node.prev = self.head
        node.next = self.head.next
        
        self.head.next.prev = node
        self.head.next = node

    def get(self, key: int) -> int:
        if key in self.cache:
            node = self.cache[key]
            # Since it was just accessed, move it to the front
            self._remove(node)
            self._add_to_head(node)
            return node.val
        return -1

    def put(self, key: int, value: int) -> None:
        if key in self.cache:
            # If the key exists, update its value and move to the front
            node = self.cache[key]
            self._remove(node)
            node.val = value
            self._add_to_head(node)
        else:
            # If at capacity, remove the Least Recently Used node (right before tail)
            if len(self.cache) >= self.capacity:
                lru = self.tail.prev
                self._remove(lru)
                del self.cache[lru.key]
            
            # Create the new node, add it to the hash map and the linked list head
            new_node = Node(key, value)
            self.cache[key] = new_node
            self._add_to_head(new_node)
