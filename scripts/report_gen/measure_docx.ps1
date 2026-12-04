param(
    [string]$DocPath = "e:\Human_vs_Undead\docs\HvU_Release_Evaluation_Report.docx"
)
$word = New-Object -ComObject Word.Application
$word.Visible = $false
$word.DisplayAlerts = 0
try {
    $doc = $word.Documents.Open($DocPath, $false, $true)
    $doc.Repaginate()
    for ($i = 1; $i -le 30; $i++) {
        $sName = "chap_start_$i"
        $eName = "chap_end_$i"
        if ($doc.Bookmarks.Exists($sName) -and $doc.Bookmarks.Exists($eName)) {
            $sp = $doc.Bookmarks.Item($sName).Range.Information(3)
            $ep = $doc.Bookmarks.Item($eName).Range.Information(3)
            $len = $ep - $sp + 1
            Write-Output ("CH_{0:D2}: start={1} end={2} pages={3}" -f $i, $sp, $ep, $len)
        }
    }
    $tot = $doc.ComputeStatistics(2)
    Write-Output ("TOTAL_PAGES=" + $tot)
    $doc.Close($false)
} finally {
    $word.Quit()
}
