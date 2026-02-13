class Solution:
    def countNegatives(self, grid: List[List[int]]) -> int:
        counter=0
        for i in grid: 
            start = 0
            end=len(i)-1
            occ1=occ2=-1
            flag=False
            while start<= end:
                mid= start + (end-start)//2
                if i[mid]<0:
                    occ1=mid
                    end=mid -1
                    flag=True
                else:
                    start= mid+1
            
            start=occ1
            end=len(i)-1
            while start<= end:
                mid= start + (end-start)//2
                if i[mid]<0:
                    occ2=mid
                    start=mid + 1
                    flag=True
                else:
                    end= mid-1

            if flag == True: 
                count= occ2-occ1+1
            else:
                count = 0
            counter+=count

        return counter



        
