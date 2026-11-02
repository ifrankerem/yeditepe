 typedef int QueueItemType;

 class Queue {
 public:
     Queue();
     Queue(const Queue& Q);             // deep copy, same order
     ~Queue();                          // no leaks
     Queue& operator=(const Queue&) = delete;

     bool isEmpty() const;
     bool enqueue(QueueItemType newItem);
     bool dequeue();                              // false if empty
     bool dequeue(QueueItemType& queueFront);     // false if empty, value unchanged
     bool getFront(QueueItemType& queueFront) const; // false if empty, value unchanged
 private:
     struct QueueNode {
         QueueItemType item;
         QueueNode* next;
     };
     QueueNode* backPtr;                // the ONLY data member
 };


 