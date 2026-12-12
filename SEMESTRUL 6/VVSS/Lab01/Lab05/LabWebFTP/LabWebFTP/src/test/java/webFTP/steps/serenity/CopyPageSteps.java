package webFTP.steps.serenity;

import net.thucydides.core.annotations.Step;
import webFTP.pages.CopyPage;

public class CopyPageSteps {

    CopyPage copyPage;

    @Step
    public void copy_to(String targetPath) {
        copyPage.enter_target_directory(targetPath);
        copyPage.click_copy_confirmation();
    }
}
