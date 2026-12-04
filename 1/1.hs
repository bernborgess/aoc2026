import qualified Data.Map.Strict as M
import Data.List (foldl', sortOn)
import Data.Ord (Down(..))

readInts :: IO [Int]
readInts = map read . lines <$> getContents

selectN :: Ord b => Int -> (Int -> b) -> M.Map Int Int -> [(Int,Int)]
selectN n order = take n . sortOn (order . snd) . M.toList

main :: IO ()
main = do
    numbers <- readInts

    -- Fold the list, keeping a map of occurences
    let count = foldl' (\m x -> M.insertWith (+) x 1 m)
                    M.empty numbers

    -- Fold the map, keeping only the top 3 most popular
    let top3 = selectN 3 Down count
    let bottom3 = selectN 3 id count

    -- Multiply the ids and print
    print $ product $ map fst top3
    print $ product $ map fst bottom3


