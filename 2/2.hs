
getPos :: Char -> Int
getPos 'r' = 0
getPos 'o' = 1
getPos 'y' = 2
getPos 'g' = 3
getPos 'b' = 4
getPos 'v' = 5
getPos  _  = -1

main :: IO ()
main = do
    program <- getLine

    let fn :: Int -> Char -> Int
        fn pos cmd = 
            let k = getPos cmd - pos `mod` 6
             in pos + k + if k < 1 then 6 else 0

        pos = foldl fn 0 program
        
    print pos
