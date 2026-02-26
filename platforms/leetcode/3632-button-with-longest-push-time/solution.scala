object Solution {
    def buttonWithLongestTime(events: Array[Array[Int]]): Int = {
        // 1. Transform input to a sequence of (ID, Time)
        val eventList = events.map(e => (e(0), e(1))).toList

        // 2. Pair each event with its predecessor
        // Prepending (0,0) ensures the first event is paired as ((0,0), firstEvent)
        val paddedEvents = (0, 0) :: eventList
        
        // 3. zip with the tail to create pairs: ((prevID, prevT), (currID, currT))
        val durations = paddedEvents.zip(eventList).map {
            case ((_, tPrev), (idCurr, tCurr)) => (idCurr, tCurr - tPrev)
        }

        // 4. Standard functional reduction to find the answer
        val maxDuration = durations.map(_._2).max
        
        durations
            .filter(_._2 == maxDuration)
            .map(_._1)
            .min     
    }
}
