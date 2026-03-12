func getImportance(employees []*Employee, id int) int {
    var importance int
    var getImp func(i int)
    getImp = func(i int) {
        for _, emp := range employees {
            if emp.Id == i {
                importance += emp.Importance
                for _, sub := range emp.Subordinates {
                    getImp(sub)
                }
            }
        }
    }
    getImp(id)
    return importance
}
